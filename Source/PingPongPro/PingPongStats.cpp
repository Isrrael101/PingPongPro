#include "PingPongStats.h"

void UPingPongStats::RecordHit(int32 PlayerIndex)
{
	if (PlayerIndex == 0)
	{
		Player1Stats.HitsCount++;
	}
	else if (PlayerIndex == 1)
	{
		Player2Stats.HitsCount++;
	}
}

void UPingPongStats::ResetStats()
{
	Player1Stats = FPlayerStats();
	Player2Stats = FPlayerStats();
}

FString UPingPongStats::GetStatsAsString()
{
	return FString::Printf(TEXT("P1 - Score: %d | Hits: %d | P2 - Score: %d | Hits: %d"),
		Player1Stats.Score, Player1Stats.HitsCount,
		Player2Stats.Score, Player2Stats.HitsCount);
}
