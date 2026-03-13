#include "SpectatorChatManager.h"

ASpectatorChatManager::ASpectatorChatManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASpectatorChatManager::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("Spectator Chat Manager initialized"));
}

void ASpectatorChatManager::SendMessage(const FString& SenderName, const FString& Message)
{
	FSpectatorChatMessage NewMessage;
	NewMessage.SenderName = SenderName;
	NewMessage.Message = Message;
	NewMessage.Timestamp = GetWorld()->GetTimeSeconds();
	NewMessage.bIsSystemMessage = false;

	AddToHistory(NewMessage);

	UE_LOG(LogTemp, Warning, TEXT("[CHAT] %s: %s"), *SenderName, *Message);
}

void ASpectatorChatManager::SendSystemMessage(const FString& Message)
{
	FSpectatorChatMessage NewMessage;
	NewMessage.SenderName = TEXT("SYSTEM");
	NewMessage.Message = Message;
	NewMessage.Timestamp = GetWorld()->GetTimeSeconds();
	NewMessage.bIsSystemMessage = true;

	AddToHistory(NewMessage);

	UE_LOG(LogTemp, Warning, TEXT("[SYSTEM] %s"), *Message);
}

void ASpectatorChatManager::GetChatHistory(TArray<FSpectatorChatMessage>& OutMessages, int32 MaxMessages) const
{
	int32 StartIdx = FMath::Max(0, ChatHistory.Num() - MaxMessages);
	for (int32 i = StartIdx; i < ChatHistory.Num(); ++i)
	{
		OutMessages.Add(ChatHistory[i]);
	}
}

void ASpectatorChatManager::ClearChatHistory()
{
	ChatHistory.Empty();
	UE_LOG(LogTemp, Warning, TEXT("Chat history cleared"));
}

void ASpectatorChatManager::AddToHistory(const FSpectatorChatMessage& Message)
{
	ChatHistory.Add(Message);

	// Keep only last MAX_CHAT_HISTORY messages
	if (ChatHistory.Num() > MAX_CHAT_HISTORY)
	{
		ChatHistory.RemoveAt(0);
	}
}
