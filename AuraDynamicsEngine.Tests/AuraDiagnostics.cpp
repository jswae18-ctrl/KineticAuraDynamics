#include <gtest/gtest.h>

#include "../AuraPlatform/Diagnostics/AuraDiagnostics.h"
#include "../AuraPlatform/Diagnostics/Sinks/AuraFileDiagnosticSink.h"
#include "../AuraPlatform/Diagnostics/AuraMetrics.h"

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>


TEST(AuraDiagnosticsTests, EventStoresDiagnosticInformation)
{
    AuraDiagnosticEvent event(
        AuraID("test.event"),
        AuraID("test.source"),
        AuraDiagnosticSeverity::Warning,
        "Something unusual happened."
    );

    EXPECT_EQ(event.GetEventId(), AuraID("test.event"));
    EXPECT_EQ(event.GetSourceId(), AuraID("test.source"));
    EXPECT_EQ(event.GetSeverity(), AuraDiagnosticSeverity::Warning);
    EXPECT_EQ(event.GetMessage(), "Something unusual happened.");

    EXPECT_FALSE(event.GetError().has_value());
}


TEST(AuraDiagnosticsTests, EventCanStoreAuraError)
{
    AuraDiagnosticEvent event(
        AuraID("test.error.event"),
        AuraID("test.error.source"),
        AuraDiagnosticSeverity::Error,
        "Command could not be found.",
        AuraError(AuraErrorCode::NotFound)
    );

    ASSERT_TRUE(event.GetError().has_value());

    EXPECT_EQ(
        event.GetError()->GetErrorCode(),
        AuraErrorCode::NotFound
    );
}


TEST(AuraDiagnosticsTests, DiagnosticsRoutesEventToFileSink)
{
    const std::filesystem::path logPath =
        "AuraDiagnosticsTest.log";

    std::filesystem::remove(logPath);

    {
        AuraDiagnostics diagnostics;

        auto fileSink =
            std::make_unique<AuraFileDiagnosticSink>(logPath);

        ASSERT_TRUE(fileSink->IsOpen());

        diagnostics.AddSink(std::move(fileSink));

        ASSERT_EQ(diagnostics.GetSinkCount(), 1u);

        AuraDiagnosticEvent event(
            AuraID("test.routing.event"),
            AuraID("aura.test"),
            AuraDiagnosticSeverity::Error,
            "Diagnostic routing test.",
            AuraError(AuraErrorCode::NotFound)
        );

        diagnostics.Report(event);
    }

    ASSERT_TRUE(std::filesystem::exists(logPath));

    std::ifstream logFile(logPath);
    ASSERT_TRUE(logFile.is_open());

    std::stringstream buffer;
    buffer << logFile.rdbuf();

    const std::string contents = buffer.str();

    EXPECT_NE(contents.find("ERROR"), std::string::npos);
    EXPECT_NE(contents.find("aura.test"), std::string::npos);
    EXPECT_NE(contents.find("test.routing.event"), std::string::npos);
    EXPECT_NE(contents.find("Diagnostic routing test."), std::string::npos);
    EXPECT_NE(contents.find("NotFound"), std::string::npos);

    logFile.close();

    std::filesystem::remove(logPath);
}

// TEST 51: Metrics
TEST(AuraDiagnosticsTests, TracksCountersAndGaugesByAuraID)
{
    AuraMetrics metrics;
    const AuraID commandsExecutedID("Metrics.CommandsExecuted");
    const AuraID frameTimeGaugeID("Metrics.FrameTimeMs");

    // Rejects empty metric identities
    EXPECT_FALSE(metrics.IncrementCounter(AuraID{}).Succeeded());
    EXPECT_FALSE(metrics.SetGauge(AuraID{}, 16.6).Succeeded());

    // Tracks cumulative counters
    EXPECT_EQ(metrics.GetCounter(commandsExecutedID), 0u);
    ASSERT_TRUE(metrics.IncrementCounter(commandsExecutedID).Succeeded());
    ASSERT_TRUE(metrics.IncrementCounter(commandsExecutedID, 4).Succeeded());
    EXPECT_EQ(metrics.GetCounter(commandsExecutedID), 5u);

    // Tracks latest gauge readings
    EXPECT_FALSE(metrics.GetGauge(frameTimeGaugeID).has_value());
    ASSERT_TRUE(metrics.SetGauge(frameTimeGaugeID, 8.25).Succeeded());
    ASSERT_TRUE(metrics.SetGauge(frameTimeGaugeID, 12.50).Succeeded());
    ASSERT_TRUE(metrics.GetGauge(frameTimeGaugeID).has_value());
    EXPECT_DOUBLE_EQ(*metrics.GetGauge(frameTimeGaugeID), 12.50);

    // Reset clears recorded measurements
    metrics.Reset();
    EXPECT_EQ(metrics.GetCounter(commandsExecutedID), 0u);
    EXPECT_FALSE(metrics.GetGauge(frameTimeGaugeID).has_value());
}
