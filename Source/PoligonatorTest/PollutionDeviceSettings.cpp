// Copyright Epic Games, Inc. All Rights Reserved.

#include "PollutionDeviceSettings.h"
#include "Curves/CurveFloat.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"

EDataValidationResult UPollutionDeviceSettings::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	if (GreetingDuration < 0.0f)
	{
		Context.AddError(NSLOCTEXT("PollutionDeviceSettings", "InvalidGreetingDuration", "GreetingDuration must be non-negative."));
		Result = EDataValidationResult::Invalid;
	}

	if (MeasurementInterval <= 0.0f)
	{
		Context.AddError(NSLOCTEXT("PollutionDeviceSettings", "InvalidMeasurementInterval", "MeasurementInterval must be greater than zero."));
		Result = EDataValidationResult::Invalid;
	}

	if (DisplaySlotCount < 1)
	{
		Context.AddError(NSLOCTEXT("PollutionDeviceSettings", "InvalidDisplaySlotCount", "DisplaySlotCount must be at least 1."));
		Result = EDataValidationResult::Invalid;
	}

	if (MaxZonePeakValue < 0.0f)
	{
		Context.AddError(NSLOCTEXT("PollutionDeviceSettings", "InvalidMaxZonePeakValue", "MaxZonePeakValue must be non-negative."));
		Result = EDataValidationResult::Invalid;
	}

	return Result;
}
#endif
