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
	
	UFUNCTION(BlueprintCallable)
	FUniqueNetIdRepl GetPlayerId(FName KeyName = "KeyName");
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void PlayerLeave(FUniqueNetIdRepl NetId, FName KeyName = "KeyName");
	
	void HandleCreateLobbyCompleted(FName LobbyName, bool bWasSuccessful);
	
	
 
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
	
	FDelegateHandle CreateLobbyDelegateHandle;  

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;

};
