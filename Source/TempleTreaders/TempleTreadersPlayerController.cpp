// Copyright Epic Games, Inc. All Rights Reserved.


#include "TempleTreadersPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "TempleTreadersCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "TempleTreaders.h"
#include "Widgets/Input/SVirtualJoystick.h"

#include "TTGameStateBase.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Interfaces/OnlineSessionInterface.h"

ATempleTreadersPlayerController::ATempleTreadersPlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = ATempleTreadersCameraManager::StaticClass();
}

void ATempleTreadersPlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	// only spawn touch controls on local player controllers
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogTempleTreaders, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void ATempleTreadersPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
	
}

FUniqueNetIdRepl ATempleTreadersPlayerController::GetPlayerId(FName KeyName)
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
    
	FUniqueNetIdRepl NetId = Identity->GetUniquePlayerId(0);
    
	//PlayerLeave_Implementation(NetId, KeyName);
	
	UE_LOG(LogTemp, Warning, TEXT("Fetching player Id"));
	
	return NetId;
}

void ATempleTreadersPlayerController::PlayerLeave_Implementation(FUniqueNetIdRepl NetId, FName KeyName)
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
    
	UE_LOG(LogTemp, Warning, TEXT("Removing player from lobby"));
	 
	Session->UnregisterPlayer(KeyName, *NetId);
}

void ATempleTreadersPlayerController::SetupNotifications()
{
	// Tutorial 7: EOS Lobbies are great as there are notifications sent for our backend when there are changes to lobbies (ex: Participant Joins/Leaves, lobby or lobby member data is updated, etc...) 
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
 
	// In this tutorial we're only giving an example of a notification for when a participant joins/leaves the lobby. The approach is similar for other notifications. 
	
	Session->AddOnSessionParticipantLeftDelegate_Handle(FOnSessionParticipantLeftDelegate::CreateUObject(
		this,
		&ThisClass::HandleParticipantChanged)); 

}
 
void ATempleTreadersPlayerController::HandleParticipantChanged(FName EOSLobbyName, const FUniqueNetId& NetId, EOnSessionParticipantLeftReason EReason)
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
	Session->UnregisterPlayer(TEXT("KeyName"), NetId);
	if(GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Player Left"));
}
