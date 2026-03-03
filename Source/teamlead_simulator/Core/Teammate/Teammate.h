// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "UObject/Object.h"
#include "Teammate.generated.h"

class UProductionSubsystem;
class UTimeManager;
enum class EProgrammerSkillName : uint8;

UENUM(BlueprintType)
enum class EProgrammerLevel : uint8
{
	Junior,
	Middle,
	Senior,
	Dmitriy
};

USTRUCT(BlueprintType)
struct FTeammateInitData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Name;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString NameInTvoritPadezh;

	UPROPERTY()
	TArray<EProgrammerSkillName> Skills;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EProgrammerLevel ProgrammerLevel = EProgrammerLevel::Junior;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UTexture2D* Avatar = nullptr;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
	FOnTeammateMessageSent,
	UTexture2D*, Avatar,
	const FText&, SenderName, 
	const FText&, Time, 
	const FText&, Message
);

class UTask;
/**
 * 
 */
UCLASS(BlueprintType, Blueprintable, EditInlineNew, DefaultToInstanced)
class TEAMLEAD_SIMULATOR_API UTeammate : public UObject
{
	GENERATED_BODY()

public:
	void Init(const FTeammateInitData& InitData);
	void UpdateData(const FTeammateInitData& NewData);
	void TakeTask(UTask* Task);
	bool IsAvailable() const { return CurrentTask == nullptr; };
	
	UPROPERTY(BlueprintAssignable)
	FOnTeammateMessageSent OnTeammateMessageSent;
	
	UTask* GetCurrentTask() const { return CurrentTask; }
	UTexture2D* GetAvatar() const { return Avatar; }
	TArray<EProgrammerSkillName> GetSkills() const { return SkillsArray; }
	const FString& GetTeammateName() const { return Name; }
	const FString& GetTeammateNameInTvoritPadezh() const { return NameInTvoritPadezh; }

protected:
	virtual void BeginDestroy() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Teammate")
	FString Name = "NewTeammateName";

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Teammate")
	FString NameInTvoritPadezh = "NewTeammatomName";

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Teammate")
	EProgrammerLevel ProgrammerLevel = EProgrammerLevel::Junior;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Teammate")
	TArray<EProgrammerSkillName> SkillsArray;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Teammate")
	UTexture2D* Avatar = nullptr;

private:
	void AskHelpInChat() const;
	void SendDecidedItMyselfMsgInChat() const;

	UFUNCTION()
	void OnTimeChanged();
	void WorkOnTask();
	
	float SkillLevel = 0.2f;
	
	UPROPERTY()
	UTask* CurrentTask = nullptr;

	UPROPERTY()
	TArray<UTask*> TaskArray;

	UPROPERTY()
	UTimeManager* TimeManager;

	int32 CalculateMissingSkillsPenalty(const UTask* Task) const;

	UPROPERTY()
	UProductionSubsystem* ProductionSubsystem;
};
