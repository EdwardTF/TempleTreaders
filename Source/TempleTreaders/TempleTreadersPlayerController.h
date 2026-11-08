// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "TempleTreadersPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;

/**
 *  Simple first person Player Controller
 *  Manages the input mapping context.
 *  Overrides the Player Camera Manager class.
 */
UCLASS(abstract)
class TEMPLETREADERS_API ATempleTreadersPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	/** Constructor */
	ATempleTreadersPlayerController();
	void SetupNotifications();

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
	FUniqueNetIdRepl GetPlayerId(FName KeyName = "KeyName");
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void PlayerLeave(FUniqueNetIdRepl NetId, FName KeyName = "KeyName");
	
	
	
	// Callback function. This function will run when a lobby participant joins / leaves.
	void HandleParticipantChanged(FName EOSLobbyName, const FUniqueNetId& NetId, EOnSessionParticipantLeftReason EReason); 

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	TObjectPtr<UUserWidget> MobileControlsWidget;
	

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString LobbyLevel;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString TempleLevel;
	
	UFUNCTION(BlueprintCallable)
	void ExitTemple();
	
	UFUNCTION(BlueprintCallable)
	void StartGame();
};
