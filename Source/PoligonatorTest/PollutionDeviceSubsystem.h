// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PollutionDeviceSubsystem.generated.h"

class AActor;

/**
 * World-scoped registry for active pollution zones and portable device bodies.
 */
UCLASS()
class POLIGONATORTEST_API UPollutionDeviceSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/** Registers a pollution zone actor implementing UPollutionZoneSource for sampling queries. */
	UFUNCTION(BlueprintCallable, Category = "PollutionDevice|Registry")
	void RegisterPollutionZone(AActor* ZoneActor);

	/** Unregisters a pollution zone actor from active sampling queries. */
	UFUNCTION(BlueprintCallable, Category = "PollutionDevice|Registry")
	void UnregisterPollutionZone(AActor* ZoneActor);

	/** Returns all valid registered pollution zone actors in this world. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Registry")
	TArray<AActor*> GetRegisteredPollutionZones() const;

	/** Registers a device body actor for modular part docking discovery. */
	UFUNCTION(BlueprintCallable, Category = "PollutionDevice|Registry")
	void RegisterDeviceBody(AActor* DeviceBodyActor);

	/** Unregisters a device body actor from docking discovery. */
	UFUNCTION(BlueprintCallable, Category = "PollutionDevice|Registry")
	void UnregisterDeviceBody(AActor* DeviceBodyActor);

	/** Returns all valid registered device body actors in this world. */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Registry")
	TArray<AActor*> GetRegisteredDeviceBodies() const;

	virtual void Deinitialize() override;

private:
	mutable TArray<TWeakObjectPtr<AActor>> RegisteredPollutionZones;
	mutable TArray<TWeakObjectPtr<AActor>> RegisteredDeviceBodies;

	void RegisterActorUnique(TArray<TWeakObjectPtr<AActor>>& Registry, AActor* Actor);
	void UnregisterActor(TArray<TWeakObjectPtr<AActor>>& Registry, AActor* Actor);
	static TArray<AActor*> GatherValidActors(TArray<TWeakObjectPtr<AActor>>& Registry);
};
