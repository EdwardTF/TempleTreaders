// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TempleTreadersGameMode.generated.h"

/**
 *  Simple GameMode for a first person game
 */
UCLASS(abstract)
class ATempleTreadersGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATempleTreadersGameMode();
	
	//UFUNCTION(BlueprintCallable)
	//virtual void PostLogin(APlayerController* NewPlayerController) override;
	
};



