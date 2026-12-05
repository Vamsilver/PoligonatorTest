// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "PollutionDeviceTypes.generated.h"

/**
 * Operational states of the air pollution meter.
 */
UENUM(BlueprintType)
enum class EDeviceState : uint8
{
	PoweredOff = 0 UMETA(DisplayName = "Powered Off"),
	Greeting UMETA(DisplayName = "Greeting"),
	ActiveMode UMETA(DisplayName = "Active Mode"),
	ErrorNoIntake UMETA(DisplayName = "Error: No Intake")
};

/**
 * Measurement modes supported by the device.
 */
UENUM(BlueprintType)
enum class EMeasurementMode : uint8
{
	None = 0 UMETA(DisplayName = "None"),
	Single UMETA(DisplayName = "Single"),
	Continuous UMETA(DisplayName = "Continuous"),
	Total UMETA(DisplayName = "Total")
};

/**
 * Air pollution categories detected by the device.
 */
UENUM(BlueprintType)
enum class EPollutionType : uint8
{
	None = 0 UMETA(DisplayName = "None"),
	Dust UMETA(DisplayName = "Dust"),
	Gas UMETA(DisplayName = "Gas"),
	Chemical UMETA(DisplayName = "Chemical")
};

/**
 * Modular physical parts that compose the device.
 */
UENUM(BlueprintType)
enum class EDevicePartType : uint8
{
	Body = 0 UMETA(DisplayName = "Body"),
	PowerUnit UMETA(DisplayName = "Power Unit"),
	AirIntake UMETA(DisplayName = "Air Intake")
};

/**
 * Physical 3D buttons mounted on the device body.
 */
UENUM(BlueprintType)
enum class EDeviceButtonType : uint8
{
	Power = 0 UMETA(DisplayName = "Power"),
	ModeSingle UMETA(DisplayName = "Mode: Single"),
	ModeContinuous UMETA(DisplayName = "Mode: Continuous"),
	ModeTotal UMETA(DisplayName = "Mode: Total"),
	Reset UMETA(DisplayName = "Reset")
};

/**
 * Single pollution reading sampled at a world position.
 */
USTRUCT(BlueprintType)
struct POLIGONATORTEST_API FPollutionReading
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PollutionDevice|Reading", meta = (ToolTip = "Measured pollution value at the sampled world location."))
	float Value = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PollutionDevice|Reading", meta = (ToolTip = "Dominant pollution type at the sampled world location."))
	EPollutionType PollutionType = EPollutionType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PollutionDevice|Reading", meta = (ToolTip = "True when the sampling point lies inside at least one active pollution zone."))
	bool bIsInZone = false;
};

/**
 * Accumulated measurement session statistics for the active mode.
 */
USTRUCT(BlueprintType)
struct POLIGONATORTEST_API FDeviceSessionStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PollutionDevice|Session", meta = (ToolTip = "Number of samples recorded in the current mode."))
	int32 SampleCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PollutionDevice|Session", meta = (ToolTip = "Accumulated sum of sample values in the current mode."))
	float SampleSum = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PollutionDevice|Session", meta = (ToolTip = "Raw value recorded by the most recent sample."))
	float LastRawValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PollutionDevice|Session", meta = (ToolTip = "Pollution type recorded by the most recent sample."))
	EPollutionType LastPollutionType = EPollutionType::None;
};
