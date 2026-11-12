// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "TTPlayerController.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class TEMPLETREADERS_API ATTPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString TempleLevel;

	FName LobbyName = "LobbyName";
	
	FString ConnectString;

	FDelegateHandle JoinSessionDelegateHandle;

	FDelegateHandle FindLobbiesDelegateHandle;

	FOnlineSessionSearchResult* SessionToJoin;
	
	FDelegateHandle LoginDelegateHandle;

	FDelegateHandle CreateLobbyDelegateHandle;
	
	virtual void BeginPlay();

	UFUNCTION(BlueprintCallable)
	void Login();
 
	void HandleLoginCompleted(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);

	UFUNCTION(BlueprintCallable)
	void CreateLobby(FName KeyName = "KeyName", FString KeyValue = "KeyValue");

	void HandleCreateLobbyCompleted(FName LobbyName, bool bWasSuccessful);

	UFUNCTION(BlueprintCallable)
	void FindLobby(FName SearchKey = "KeyName", FString SearchValue = "KeyValue");

	void HandleFindLobbyCompleted(bool bWasSuccessful, TSharedRef<FOnlineSessionSearch> Search);

	UFUNCTION(BlueprintCallable)
	void JoinLobby();
	
	UFUNCTION(BlueprintCallable)
	void StartGame();

	void HandleJoinLobbyCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
};
