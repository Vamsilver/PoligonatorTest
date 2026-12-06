// Copyright Epic Games, Inc. All Rights Reserved.

#include "PollutionDeviceSubsystem.h"
#include "PollutionZoneSource.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"

void UPollutionDeviceSubsystem::RegisterPollutionZone(AActor* ZoneActor)
{
	if (!IsValid(ZoneActor) || !ZoneActor->Implements<UPollutionZoneSource>())
	{
		return;
	}

	RegisterActorUnique(RegisteredPollutionZones, ZoneActor);
}

void UPollutionDeviceSubsystem::UnregisterPollutionZone(AActor* ZoneActor)
{
	UnregisterActor(RegisteredPollutionZones, ZoneActor);
}

TArray<AActor*> UPollutionDeviceSubsystem::GetRegisteredPollutionZones() const
{
	return GatherValidActors(RegisteredPollutionZones);
}

void UPollutionDeviceSubsystem::RegisterDeviceBody(AActor* DeviceBodyActor)
{
	if (!IsValid(DeviceBodyActor))
	{
		return;
	}

	RegisterActorUnique(RegisteredDeviceBodies, DeviceBodyActor);
}

void UPollutionDeviceSubsystem::UnregisterDeviceBody(AActor* DeviceBodyActor)
{
	UnregisterActor(RegisteredDeviceBodies, DeviceBodyActor);
}

TArray<AActor*> UPollutionDeviceSubsystem::GetRegisteredDeviceBodies() const
{
	return GatherValidActors(RegisteredDeviceBodies);
}

void UPollutionDeviceSubsystem::Deinitialize()
{
	RegisteredPollutionZones.Reset();
	RegisteredDeviceBodies.Reset();
	Super::Deinitialize();
}

void UPollutionDeviceSubsystem::RegisterActorUnique(TArray<TWeakObjectPtr<AActor>>& Registry, AActor* Actor)
{
	if (!IsValid(Actor) || Actor->IsActorBeingDestroyed())
	{
		return;
	}

	const UWorld* MyWorld = GetWorld();
	if (MyWorld && Actor->GetWorld() != MyWorld)
	{
		return;
	}

	Registry.RemoveAllSwap([Actor](const TWeakObjectPtr<AActor>& Entry)
	{
		return !Entry.IsValid() || Entry.Get() == Actor;
	});
	Registry.Add(Actor);
}

void UPollutionDeviceSubsystem::UnregisterActor(TArray<TWeakObjectPtr<AActor>>& Registry, AActor* Actor)
{
	Registry.RemoveAllSwap([Actor](const TWeakObjectPtr<AActor>& Entry)
	{
		return !Entry.IsValid() || Entry.Get() == Actor;
	});
}

TArray<AActor*> UPollutionDeviceSubsystem::GatherValidActors(TArray<TWeakObjectPtr<AActor>>& Registry)
{
	TArray<AActor*> Result;
	Result.Reserve(Registry.Num());

	for (int32 Index = Registry.Num() - 1; Index >= 0; --Index)
	{
		AActor* Actor = Registry[Index].Get();
		if (!IsValid(Actor) || Actor->IsActorBeingDestroyed())
		{
			Registry.RemoveAtSwap(Index, 1, EAllowShrinking::No);
		}
	}

	for (const TWeakObjectPtr<AActor>& Entry : Registry)
	{
		if (AActor* Actor = Entry.Get())
		{
			Result.Add(Actor);
		}
	}

	return Result;
}
