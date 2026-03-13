#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Containers/List.h"
#include "SpectatorChatManager.generated.h"

/**
 * Chat message structure
 */
USTRUCT(BlueprintType)
struct FSpectatorChatMessage
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FString SenderName;

	UPROPERTY(BlueprintReadWrite)
	FString Message;

	UPROPERTY(BlueprintReadWrite)
	float Timestamp = 0.f;

	UPROPERTY(BlueprintReadWrite)
	bool bIsSystemMessage = false;
};

/**
 * Manages chat between spectators watching a stream
 */
UCLASS()
class PINGPONGPRO_API ASpectatorChatManager : public AActor
{
	GENERATED_BODY()

public:
	ASpectatorChatManager();

	virtual void BeginPlay() override;

	// === CHAT FUNCTIONS ===

	/** Send a chat message */
	UFUNCTION(BlueprintCallable, Category = "Chat")
	void SendMessage(const FString& SenderName, const FString& Message);

	/** Send system message (e.g. "Player X joined") */
	UFUNCTION(BlueprintCallable, Category = "Chat")
	void SendSystemMessage(const FString& Message);

	/** Get chat history */
	UFUNCTION(BlueprintCallable, Category = "Chat")
	void GetChatHistory(TArray<FSpectatorChatMessage>& OutMessages, int32 MaxMessages = 50) const;

	/** Clear chat history */
	UFUNCTION(BlueprintCallable, Category = "Chat")
	void ClearChatHistory();

	/** Get unread message count */
	UFUNCTION(BlueprintCallable, Category = "Chat")
	int32 GetUnreadMessageCount() const { return ChatHistory.Num(); }

private:
	// Chat message history (limited to last 100 messages)
	TArray<FSpectatorChatMessage> ChatHistory;

	static const int32 MAX_CHAT_HISTORY = 100;

	/** Add message to history */
	void AddToHistory(const FSpectatorChatMessage& Message);
};
