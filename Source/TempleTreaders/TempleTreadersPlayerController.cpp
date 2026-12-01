// Copyright Epic Games, Inc. All Rights Reserved.


#include "TempleTreadersPlayerController.h"

#include <eos_lobby.h>

#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "OnlineSessionSettings.h"
#include "TempleTreadersCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "TempleTreaders.h"
#include "Widgets/Input/SVirtualJoystick.h"

#include "TTGameStateBase.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Online/OnlineSessionNames.h"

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
	
	Login();
}

void ATempleTreadersPlayerController::Login()
{
   
    IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
    IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface(); // This is the generic OSS interface that will access the EOS OSS.
 
    //Check if player is not logged in before continuing
    
    FUniqueNetIdPtr NetId = Identity->GetUniquePlayerId(0);
 
    if (NetId != nullptr && Identity->GetLoginStatus(0) == ELoginStatus::LoggedIn)
    {
        UE_LOG(LogTemp, Warning, TEXT("Already logged in: %s"), *Identity->GetPlayerNickname(0));
        return; 
    }
    
    //Bind our function for when the player login is completed

    LoginDelegateHandle = 
	Identity->AddOnLoginCompleteDelegate_Handle(
        0,
        FOnLoginCompleteDelegate::CreateUObject(
            this,
            &ThisClass::HandleLoginCompleted));
 
    
    FOnlineAccountCredentials Credentials("AccountPortal","", "");
    
    UE_LOG(LogTemp, Warning, TEXT("Logging into EOS Portal...")); // Log to the UE logs that we are trying to log in. 
        
    if (!Identity->Login(0, Credentials))
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to login... ")); // Log to the UE logs that we are trying to log in.
        // Clear our handle and reset the delegate. 
        Identity->ClearOnLoginCompleteDelegate_Handle(0, LoginDelegateHandle);
        LoginDelegateHandle.Reset();			
    } 
}      






void ATempleTreadersPlayerController::HandleLoginCompleted(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error)
{

    IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
    IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();

    if (bWasSuccessful)
    {
        //OnSucessfulLogin(); //Event called on login Complete
        UE_LOG(LogTemp, Log, TEXT("Login callback completed!"));
        if(GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Logged In!"));
    }
    else //Login failed
    {
        UE_LOG(LogTemp, Warning, TEXT("EOS login failed.")); //Print sign in failure in logs as a warning.
        if(GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Failed to Log In"));
    }

    Identity->ClearOnLoginCompleteDelegate_Handle(LocalUserNum, LoginDelegateHandle);
    LoginDelegateHandle.Reset();

}

void ATempleTreadersPlayerController::CreateLobby(FName KeyName, FString KeyValue) 
{

 
    IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
    IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
 
    CreateLobbyDelegateHandle =
        Session->AddOnCreateSessionCompleteDelegate_Handle(FOnCreateSessionCompleteDelegate::CreateUObject(
            this,
            &ThisClass::HandleCreateLobbyCompleted));
    //These are the settings for the lobby
    TSharedRef<FOnlineSessionSettings> SessionSettings = MakeShared<FOnlineSessionSettings>();
    SessionSettings->NumPublicConnections = 3; //We will test our sessions with 2 players to keep things simple
    SessionSettings->bShouldAdvertise = true; //This creates a public match and will be searchable.
    SessionSettings->bUsesPresence = false;   //No presence on dedicated server. This requires a local user.
    SessionSettings->bAllowJoinViaPresence = false;
    SessionSettings->bAllowJoinViaPresenceFriendsOnly = false;
    SessionSettings->bAllowInvites = false;    //Allow inviting players into session. This requires presence and a local user. 
    SessionSettings->bAllowJoinInProgress = false; //Once the session is started, no one can join.
    SessionSettings->bIsDedicated = false; //Session created on dedicated server.
    SessionSettings->bUseLobbiesIfAvailable = true; //For P2P we will use a lobby instead of a session
    SessionSettings->bUseLobbiesVoiceChatIfAvailable = true; //We will also enable voice
    SessionSettings->bUsesStats = true; //Needed to keep track of player stats.
    SessionSettings->Settings.Add(KeyName, FOnlineSessionSetting((KeyValue), EOnlineDataAdvertisementType::ViaOnlineService));
 
    UE_LOG(LogTemp, Warning, TEXT("Creating Lobby..."));
    if(GEngine)
                GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Creating Lobby..."));
 
    if (!Session->CreateSession(0, KeyName, *SessionSettings))
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to create Lobby!"));
        if(GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Failed to create Lobby!"));
    }
}

void ATempleTreadersPlayerController::HandleCreateLobbyCompleted(FName EOSLobbyName, bool bWasSuccessful)
{
	//This is called once our lobby is created
 
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
	if (bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Lobby: %s Created!"), *EOSLobbyName.ToString());
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Lobby Created!!"));
		FURL TravelURL;
		TravelURL.Map = LobbyLevel;
		GetWorld()->Listen(TravelURL);
		GetWorld()->ServerTravel(LobbyLevel, true);
		//Setup Notifications for when a player joins or leaves. cant he here since instance is not replicated
		SetupNotifications();

	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to create lobby!"));
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Failed to create Lobby!"));
	}
 
    
	// Clear our handle and reset the delegate. 
	Session->ClearOnCreateSessionCompleteDelegate_Handle(CreateLobbyDelegateHandle);
	CreateLobbyDelegateHandle.Reset();
}

FString ATempleTreadersPlayerController::GetPlayerUsername()
{
    
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
	if (Identity->GetLoginStatus(0) == ELoginStatus::LoggedIn)
	{
		return Identity->GetPlayerNickname(0); // Gets the Username of the player
	}
    
	return FString(); //Return nothing if Username not found
}

void ATempleTreadersPlayerController::FindLobby(FName SearchKey, FString SearchValue) //put default value for example 
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
	TSharedRef<FOnlineSessionSearch> Search = MakeShared<FOnlineSessionSearch>();
 
	// Remove the default search parameters that FOnlineSessionSearch sets up.
	Search->QuerySettings.SearchParams.Empty();
 
	Search->QuerySettings.Set(SearchKey, SearchValue, EOnlineComparisonOp::Equals); // Seach using our Key/Value pair
	Search->QuerySettings.Set(SEARCH_LOBBIES, true, EOnlineComparisonOp::Equals);
	UE_LOG(LogTemp, Warning, TEXT("Finding lobby."));
	if(GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Finding lobby!"));
    
	FindLobbiesDelegateHandle =
		Session->AddOnFindSessionsCompleteDelegate_Handle(FOnFindSessionsCompleteDelegate::CreateUObject(
			this,
			&ThisClass::HandleFindLobbyCompleted,
			Search));
 
	if (!Session->FindSessions(0, Search))
	{
		UE_LOG(LogTemp, Warning, TEXT("Finding lobby failed."));
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Finding lobby failed!"));

		// Clear our handle and reset the delegate. 
		Session->ClearOnFindSessionsCompleteDelegate_Handle(FindLobbiesDelegateHandle);
		FindLobbiesDelegateHandle.Reset();
	}
}

void ATempleTreadersPlayerController::HandleFindLobbyCompleted(bool bWasSuccessful, TSharedRef<FOnlineSessionSearch> Search)
{

	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
 
	if (bWasSuccessful)
	{
		// added code here to not run into issues when searching for sessions is successful, but the number of sessions is 0
		if (Search->SearchResults.Num() == 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("No lobbies found."));
			if(GEngine)
				GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("No lobbies found!"));
			return; 
		}

		UE_LOG(LogTemp, Warning, TEXT("Found lobby."));
		for (auto SessionInSearchResult : Search->SearchResults)
		{

			//Ensure the connection string is resolvable and store the info in ConnectString and in SessionToJoin
			if (Session->GetResolvedConnectString(SessionInSearchResult, NAME_GamePort, ConnectString))
			{
				SessionToJoin = &SessionInSearchResult; 
			}
 
			// For this course we will join the first session found automatically. Usually you would loop through all the sessions and determine which one is best to join. 
			break;            
		}
		JoinLobby();  
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Find lobby failed."));
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("No lobbies found!"));

	}
 
	// Clear our handle and reset the delegate. 
	Session->ClearOnFindSessionsCompleteDelegate_Handle(FindLobbiesDelegateHandle);
	FindLobbiesDelegateHandle.Reset();
}

void ATempleTreadersPlayerController::JoinLobby()
{
 
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
 
	JoinSessionDelegateHandle = 
		Session->AddOnJoinSessionCompleteDelegate_Handle(FOnJoinSessionCompleteDelegate::CreateUObject(
			this,
			&ThisClass::HandleJoinLobbyCompleted));

	UE_LOG(LogTemp, Warning, TEXT("Joining Lobby."));
	if(GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Joining Lobby!"));

	if (!Session->JoinSession(0, "SessionName", *SessionToJoin))
	{
		UE_LOG(LogTemp, Warning, TEXT("Join Lobby failed."));
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Join Lobby failed!"));

		// Clear our handle and reset the delegate. 
		Session->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionDelegateHandle);
		JoinSessionDelegateHandle.Reset();
	} 
}

void ATempleTreadersPlayerController::HandleJoinLobbyCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	// Tutorial 4: This function is triggered via the callback we set in JoinSession once the session is joined (or there is a failure)
 
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
	if (Result == EOnJoinSessionCompleteResult::Success)
	{
		FString ConnectionInfo = FString();
		Session->GetResolvedConnectString(SessionName, ConnectionInfo);
		if (!ConnectionInfo.IsEmpty())
		{
			ClientTravel(ConnectionInfo, TRAVEL_Absolute);
		}
        
		UE_LOG(LogTemp, Warning, TEXT("Joined lobby."));
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, TEXT("Joined lobby!"));
   
	}
	//Setup Notifications for when a player joins or leaves. cant he here since instance is not replicated
	SetupNotifications();
    
	// Clear our handle and reset the delegate. 
	Session->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionDelegateHandle);
	JoinSessionDelegateHandle.Reset();
}

void ATempleTreadersPlayerController::DestroyLobby(FName KeyName)
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
    
	if (IOnlineSessionPtr Session = Subsystem->GetSessionInterface())
	{
		DestroyLobbyDelegateHandle =
			Session->AddOnDestroySessionCompleteDelegate_Handle(FOnDestroySessionCompleteDelegate::CreateUObject(
				this,
				&ThisClass::HandleDestroyLobbyCompleted));
        
		IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
        
		FUniqueNetIdPtr PlayerId = Identity->GetUniquePlayerId(0);
		Session->DestroySession(KeyName);
	}
    
}

void ATempleTreadersPlayerController::HandleDestroyLobbyCompleted(FName KeyName, bool bSuccess)
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
    
	if (bSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Left lobby."));
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, TEXT("Left lobby!"));
        
		if (IOnlineSessionPtr Session = Subsystem->GetSessionInterface())
		{
			Session->ClearOnDestroySessionCompleteDelegates(this);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Left lobby failed."));
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, TEXT("Left lobby failed!"));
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
	if (IsRunningDedicatedServer())
	{
		IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
		IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface(); 
		IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
    
		UE_LOG(LogTemp, Warning, TEXT("Removing player from lobby"));
	 
		Session->UnregisterPlayer(KeyName, *NetId);
	}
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

void ATempleTreadersPlayerController::ExitTemple()
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
	FURL TravelURL;
	TravelURL.Map = LobbyLevel;
	GetWorld()->Listen(TravelURL);
	GetWorld()->ServerTravel(LobbyLevel, true);
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Back to Lobby"));
}

void ATempleTreadersPlayerController::StartGame()
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
	TArray<TSharedPtr<FUserOnlineAccount>>PlayerList = Identity->GetAllUserAccounts();
	

	FURL TravelURL;
	TravelURL.Map = TempleLevel;
	GetWorld()->Listen(TravelURL);
	GetWorld()->ServerTravel(TempleLevel, true);
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Starting Game"));
	UE_LOG(LogTemp, Warning, TEXT("Lobby: %i Created!"), PlayerList.Num());

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Not All players are ready"));
	UE_LOG(LogTemp, Warning, TEXT("Lobby: %i Created!"), PlayerList.Num());
}
