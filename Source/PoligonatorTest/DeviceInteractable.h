// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PollutionDeviceTypes.h"
#include "DeviceInteractable.generated.h"

class AActor;
class USceneComponent;

UINTERFACE(MinimalAPI, Blueprintable)
class UDeviceInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Unified interaction contract for modular device parts and 3D buttons.
 */
class POLIGONATORTEST_API IDeviceInteractable
{
	GENERATED_BODY()

public:
	/** Updates hover state when the player aim or cursor enters or leaves this object. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "PollutionDevice|Interaction")
	void OnHoverChanged(bool bIsHovered, AActor* Interactor);

	/** Returns true if this interactable can currently be picked up by the player. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Interaction")
	bool CanPickUp(AActor* Interactor) const;

	/** Called when the player picks up this object. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "PollutionDevice|Interaction")
	void OnPickedUp(AActor* Interactor);

	/** Called when the player releases or attempts to dock the held object. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "PollutionDevice|Interaction")
	void OnDropped(AActor* Interactor);

	/** Returns true if this object can currently be pressed or detached in cursor focus mode. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Interaction")
	bool CanPress(AActor* Interactor) const;

	/** Called when the player presses a 3D button or clicks an attached part to detach it. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "PollutionDevice|Interaction")
	void OnPressed(AActor* Interactor);

	/** Outputs the device part type and returns true for modular parts (false for buttons). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Interaction")
	bool GetDevicePartType(EDevicePartType& OutPartType) const;

	/** Returns a short localized prompt describing the available interaction for HUD display. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Interaction")
	FText GetInteractionLabel() const;

	/** Outputs the world-space sampling location for modular intake sensors and returns true if provided. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, BlueprintPure = false, Category = "PollutionDevice|Interaction")
	bool GetSamplingWorldLocation(FVector& OutWorldLocation) const;

	/** Attaches a modular device part to the specified socket component on a device body. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "PollutionDevice|Interaction")
	bool AttachToDeviceSocket(USceneComponent* TargetSocket, AActor* DeviceBody);
};
