// Copyright Epic Games, Inc. All Rights Reserved.

#include "TempleTreadersGameMode.h"

#include "OnlineSubsystem.h"
#include "TTGameInstance.h"
#include "UObject/ConstructorHelpers.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineIdentityInterface.h"


ATempleTreadersGameMode::ATempleTreadersGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
 
	//PlayerControllerClass = AEOSPlayerController::StaticClass(); // Tutorial 2: Setting the PlayerController to our custome one.
	// Tutorial 7: We don't need a derived GameSessionClass;
//#if !P2PMODE
	//GameSessionClass = AEOSGameSession::StaticClass(); // Tutorial 3: Setting the GameSession class to our custom one.
//#endif 
	//PlayerStateClass = AEOSPlayerState::StaticClass(); // Tutorial 5: Setting the PlayerState class to our custom one. 
	
	// Tutorial 3: In a real game you may want to have a waiting room before sending players to the level. You can use seamless travel to do this and persist the EOS Session across levels. 
	// This is omitted in this course to keep things simple. 
}

/*void ATempleTreadersGameMode::PostLogin(APlayerController* NewPlayerController)
{
	Super::PostLogin(NewPlayerController);
	if (NewPlayerController)
	{
		FUniqueNetIdRepl UniqueNetIDRepl;
		if (NewPlayerController->GetNetMode())
		{
			ULocalPlayer *LocalPlayerRef = NewPlayerController->GetLocalPlayer();
			if (LocalPlayerRef)
			{
				UniqueNetIDRepl = LocalPlayerRef->GetPreferredUniqueNetId(); //if the player is host
			}
			else
			{
				UNetConnection *RemoteConnection = Cast<UNetConnection>(NewPlayerController->Player); // gets controlled pawn
				check(IsValid(RemoteConnection));
				UniqueNetIDRepl = RemoteConnection->PlayerId; 
			}
		}
		else
		{
			UNetConnection *RemoteConnection = Cast<UNetConnection>(NewPlayerController->Player);
			//check(IsValid(RemoteConnection));
			UniqueNetIDRepl = RemoteConnection->PlayerId;
		}
		
		TSharedPtr<const FUniqueNetId> UniqueNetId = UniqueNetIDRepl.GetUniqueNetId();
		check(UniqueNetId != nullptr)
		IOnlineSubsystem *Subsystem = Online::GetSubsystem(NewPlayerController->GetWorld());
		IOnlineSessionPtr SessionRef = Subsystem->GetSessionInterface();
		bool bRegistrationSuccess = SessionRef->RegisterPlayer(FName ("KeyName"), *UniqueNetId, false);
		if (bRegistrationSuccess)
		{
			UE_LOG(LogTemp, Warning, TEXT("Successfully registered player"));
		}
	}
}*/
