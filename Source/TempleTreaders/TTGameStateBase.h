// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TTGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class TEMPLETREADERS_API ATTGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite)
	int NumberOfReadyPlayers;
	
protected:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString TempleLevel;
	
	UFUNCTION(BlueprintCallable)
	FUniqueNetIdRepl GetPlayerId(FName KeyName = "KeyName");
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void PlayerLeave(FUniqueNetIdRepl NetId, FName KeyName = "KeyName");
	
	UFUNCTION(BlueprintCallable)
	void ReadyUp(bool bReady);
	
	UFUNCTION(BlueprintCallable)
	void StartGame();
	
};
