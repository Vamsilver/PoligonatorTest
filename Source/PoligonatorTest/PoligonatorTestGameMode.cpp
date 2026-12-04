// Copyright Epic Games, Inc. All Rights Reserved.

#include "PoligonatorTestGameMode.h"
#include "PoligonatorTestCharacter.h"
#include "UObject/ConstructorHelpers.h"

APoligonatorTestGameMode::APoligonatorTestGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
