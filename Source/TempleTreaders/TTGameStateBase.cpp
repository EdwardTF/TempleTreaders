// Fill out your copyright notice in the Description page of Project Settings.


#include "TTGameStateBase.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "TempleTreaders.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Net/UnrealNetwork.h"


void ATTGameStateBase::GetLifetimeReplicatedProps(TArray< FLifetimeProperty > & OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATTGameStateBase, NumberOfReadyPlayers);
}


FUniqueNetIdRepl ATTGameStateBase::GetPlayerId(FName KeyName)
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
    
	FUniqueNetIdRepl NetId = Identity->GetUniquePlayerId(0);
    
	//PlayerLeave_Implementation(NetId, KeyName);
	
	UE_LOG(LogTemp, Warning, TEXT("Fetching player Id"));
	
	return NetId;
}

void ATTGameStateBase::PlayerLeave_Implementation(FUniqueNetIdRepl NetId, FName KeyName)
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineSessionPtr Session = Subsystem->GetSessionInterface();
    
	UE_LOG(LogTemp, Warning, TEXT("Removing player from lobby"));
	 
	Session->UnregisterPlayer(KeyName, *NetId);
}

void ATTGameStateBase::ReadyUp(bool bReady)
{
	if (bReady)
	{
		NumberOfReadyPlayers ++;
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("up"));
	}
	else
	{
		NumberOfReadyPlayers --;
	}
}

void ATTGameStateBase::StartGame()
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
	TArray<TSharedPtr<FUserOnlineAccount>>PlayerList = Identity->GetAllUserAccounts();
	
	if (NumberOfReadyPlayers >= PlayerList.Num())
	{
		FURL TravelURL;
		TravelURL.Map = TempleLevel;
		GetWorld()->Listen(TravelURL);
		GetWorld()->ServerTravel(TempleLevel, true);
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Starting Game"));
		UE_LOG(LogTemp, Warning, TEXT("Lobby: %i Created!"), PlayerList.Num());
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("Not All players are ready"));
		UE_LOG(LogTemp, Warning, TEXT("Lobby: %i Created!"), PlayerList.Num());
	}
	
	
}

void ATTGameStateBase::GetNumberOfPlayers()
{
	IOnlineSubsystem* Subsystem = Online::GetSubsystem(GetWorld());
	IOnlineIdentityPtr Identity = Subsystem->GetIdentityInterface();
	TArray<TSharedPtr<FUserOnlineAccount>>PlayerList = Identity->GetAllUserAccounts();
	
	NumberOfPlayers = PlayerList.Num();
}
