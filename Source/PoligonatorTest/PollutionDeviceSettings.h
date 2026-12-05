// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PollutionDeviceSettings.generated.h"

class UCurveFloat;

/**
 * Designer-configurable settings asset for the air pollution meter and pollution zones.
 */
UCLASS(Blueprintable, BlueprintType)
class POLIGONATORTEST_API UPollutionDeviceSettings : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Duration of the power-on greeting screen before entering active mode or error state. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Timing", meta = (ClampMin = "0.0", UIMin = "0.0", Units = "s", ToolTip = "Duration of the power-on greeting message in seconds."))
	float GreetingDuration = 1.5f;

	/** Whether mode or reset buttons may interrupt the greeting screen early. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Behavior", meta = (ToolTip = "Allow mode or reset button presses to skip the remaining greeting duration."))
	bool bAllowInterruptGreetingByModeButton = false;

	/** Sampling interval used in Continuous and Total measurement modes. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Timing", meta = (ClampMin = "0.05", UIMin = "0.1", Units = "s", ToolTip = "Interval in seconds between periodic samples in Continuous and Total modes."))
	float MeasurementInterval = 2.0f;

	/** Whether selecting a periodic measurement mode immediately triggers the first sample. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Behavior", meta = (ToolTip = "Take an immediate sample when Continuous or Total mode is activated."))
	bool bTriggerImmediateSampleOnModeStart = true;

	/** Whether accumulated session statistics are cleared when the air intake is detached. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Behavior", meta = (ToolTip = "Clear accumulated sample count and sum when the air intake is detached during operation."))
	bool bResetDataOnIntakeDetach = true;

	/** Whether displayed measurement values are rounded to integers. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Display", meta = (ToolTip = "Round displayed pollution values to whole numbers."))
	bool bRoundDisplayValuesToInt = true;

	/** Fixed character slot count of the device display line. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Display", meta = (ClampMin = "1", UIMin = "1", ClampMax = "32", UIMax = "32", ToolTip = "Fixed character width of the device display output."))
	int32 DisplaySlotCount = 10;

	/** Peak pollution concentration at the center of each pollution zone. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Zones", meta = (ClampMin = "0.0", UIMin = "0.0", ToolTip = "Maximum pollution value at the center of a pollution zone."))
	float MaxZonePeakValue = 200.0f;

	/** Optional default falloff curve mapping normalized center-to-edge distance [0..1] to [1..0]. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "PollutionDevice|Zones", meta = (ToolTip = "Default radial falloff curve from zone center (0) to boundary (1)."))
	TSoftObjectPtr<UCurveFloat> DefaultFalloffCurve;

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
};
