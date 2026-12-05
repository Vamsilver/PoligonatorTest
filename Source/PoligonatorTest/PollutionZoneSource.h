// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PollutionDeviceTypes.h"
#include "PollutionZoneSource.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UPollutionZoneSource : public UInterface
{
	GENERATED_BODY()
};

/**
 * Contract for querying pollution intensity and type at an arbitrary world position.
 */
class POLIGONATORTEST_API IPollutionZoneSource
{
	GENERATED_BODY()

public:
	/** Evaluates pollution concentration and zone membership at the given world location. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Zones")
	FPollutionReading SamplePollutionAtLocation(const FVector& WorldLocation) const;

	/** Returns the pollution category emitted by this zone source. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Zones")
	EPollutionType GetZonePollutionType() const;
};
