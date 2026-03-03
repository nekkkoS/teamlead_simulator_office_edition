#pragma once

#include "UObject/Interface.h"
#include "ResettableSubsystem.generated.h"

UINTERFACE(BlueprintType)
class UResettableSubsystem : public UInterface
{
	GENERATED_BODY()
};

/**
 * Интерфейс для подсистем, которые можно сбросить до начального состояния
 */
class IResettableSubsystem
{
	GENERATED_BODY()

public:
	// BlueprintNativeEvent, чтобы можно было переопределять и в BP
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetToInitialState();
};