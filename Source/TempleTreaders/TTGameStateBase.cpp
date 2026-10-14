// Fill out your copyright notice in the Description page of Project Settings.


#include "TTGameStateBase.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Interfaces/OnlineSessionInterface.h"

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
