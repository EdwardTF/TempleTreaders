// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "TTGameInstance.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EOutput : uint8
{
	Succeeded,
	Failed
};

UCLASS(Blueprintable)
class TEMPLETREADERS_API UTTGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
protected:
	
	FString ConnectString;

	FDelegateHandle JoinSessionDelegateHandle;

	FDelegateHandle FindLobbiesDelegateHandle;

	FOnlineSessionSearchResult* SessionToJoin;
	
	FDelegateHandle LoginDelegateHandle;

	FDelegateHandle CreateLobbyDelegateHandle;
	
	FDelegateHandle DestroyLobbyDelegateHandle;
	
	FDelegateHandle ParticipantLeftDelegateHandle;
	
	virtual void BeginPlay();

	UFUNCTION(BlueprintCallable)
	void Login();
 
	void HandleLoginCompleted(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);

	UFUNCTION(BlueprintCallable)
	void CreateLobby(FName KeyName = "KeyName", FString KeyValue = "KeyValue");

	void HandleCreateLobbyCompleted(FName LobbyName, bool bWasSuccessful);
	
	
	void SetupNotifications();
	
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FString GetPlayerUsername();

	UFUNCTION(BlueprintCallable)
	void FindLobby(FName SearchKey = "KeyName", FString SearchValue = "KeyValue");

	void HandleFindLobbyCompleted(bool bWasSuccessful, TSharedRef<FOnlineSessionSearch> Search);

	UFUNCTION(BlueprintCallable)
	void JoinLobby();

	void HandleJoinLobbyCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	
	UFUNCTION(BlueprintCallable)
	void DestroyLobby(FName KeyName = "KeyName");
	
	void HandleDestroyLobbyCompleted(FName KeyName, bool bSuccess);
	
	UFUNCTION(BlueprintCallable)
	void GetPlayerId(FName KeyName = "KeyName");
	
	UFUNCTION(Server, Reliable)
	void PlayerLeave(FUniqueNetIdRepl NetId, FName KeyName = "KeyName");

	
	void HandleParticipantLeft(FName EOSLobbyName, const FUniqueNetId& NetId, EOnSessionParticipantLeftReason LeaveReason);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString LobbyLevel;
};
