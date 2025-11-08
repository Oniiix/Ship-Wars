#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include <OnlineSubsystem.h>
#include <Interfaces/OnlineSessionInterface.h>
#include "OnlineManagerSubsystem.generated.h"

UCLASS()
class PROJECT_Z_API UOnlineManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
		UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess)) FName sessionName = "O3D-Session-ShipZ";
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess)) FName serverName = "O3DProg-Ship";
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess)) FString ipAddress = "0.0.0.0";

#pragma region net
	IOnlineSubsystem* online = nullptr;
	IOnlineSessionPtr session;
	TSharedPtr<FOnlineSessionSearch> sessionSearch;
#pragma endregion
private:
	UOnlineManagerSubsystem();
	void InitOnline();
	void Initialize(FSubsystemCollectionBase& _collection) override;
	void Deinitialize() override;

public:
	UFUNCTION(BlueprintCallable) void CreateServer();
	UFUNCTION(BlueprintCallable) void FindServer();
	FORCEINLINE IOnlineSubsystem* GetOnlineSubsystem() { return online; }
	FORCEINLINE IOnlineSessionPtr GetOnlineSession() { return session; }
	FORCEINLINE FName GetSessionName() { return sessionName; }

private:

	void OnCreateSessionComplete(FName _sessionName, bool _success);
	void OnFindSessionComplete(bool _success);
	void OnJoinSessionComplete(FName _sessionName, EOnJoinSessionCompleteResult::Type _result);
};
