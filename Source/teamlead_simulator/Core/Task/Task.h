// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Task.generated.h"

class UTeammate;

UENUM(BlueprintType)
enum class ETaskStatus : uint8
{
    New UMETA(DisplayName = "New"),
    InDevelopment UMETA(DisplayName = "In Development"),
    InReview UMETA(DisplayName = "In Review"),
    InTesting UMETA(DisplayName = "In Testing"),
    InProduction UMETA(DisplayName = "In Production"),
};

UENUM(BlueprintType)
enum class EProgrammerSkillName : uint8
{
    Cpp UMETA(DisplayName = "C++"),
    Blueprint UMETA(DisplayName = "Blueprints"),
    UE UMETA(DisplayName = "Unreal_Engine"),
    AI UMETA(DisplayName = "AI"),
    Animation UMETA(DisplayName = "Animation"),
    GameDesign UMETA(DisplayName = "Game_Design"),
    Shader UMETA(DisplayName = "Shaders"),
    Lighting UMETA(DisplayName = "Lighting"),
    VFX UMETA(DisplayName = "VFX"),
    Art3D UMETA(DisplayName = "3D_Art"),
    Art2D UMETA(DisplayName = "2D_Art"),
    LevelDesign UMETA(DisplayName = "Level_Design"),
    Multiplayer UMETA(DisplayName = "Multiplayer")
};

/**
 *
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTask : public UObject
{
	GENERATED_BODY()

public:

    void Init(const FString& NameIn, const int32& EstimatedHoursIn,
        const TArray<EProgrammerSkillName>& RequiredSkillsIn);

    void AssigneeTo(UTeammate* Teammate);

    void AssigneeToTeamLead() { IsTeamLeadResponsible = true; }

    bool GetIsTeamLeadResponsible() const { return IsTeamLeadResponsible; }
    
    void SubmitForReview();

    const FString& GetTaskName() const { return Name; }
    
    FString GetStatusString() const;

    ETaskStatus GetStatus() const { return Status; }

    UTeammate* GetResponsibleProgrammer() const { return ResponsibleProgrammer; }

    void SetStatus(const ETaskStatus NewStatus);

    bool GetIsReturnedFromTesting() const { return IsReturnedFromTesting; }

    void SetIsReturnedFromTesting() { IsReturnedFromTesting = true; }

    void IncrementTimeSpentHours() { TimeSpentHours++; }

    int32 GetTimeSpentHours() const { return TimeSpentHours; }

    int32 GetEstimatedHours() const { return EstimatedHours; }

    void IncrementUndiscoveredBugsCount() { UndiscoveredBugsCount++; }
    
    void DecrementUndiscoveredBugsCount() { SafeDecrement(UndiscoveredBugsCount); }

    // Для лида
    void IncreaseUndiscoveredBugsCount(const int32 FoundBugs) { SafeIncrement(UndiscoveredBugsCount, FoundBugs); }

    void ReduceUndiscoveredBugsCount(const int32 FoundBugs) { SafeDecrement(UndiscoveredBugsCount, FoundBugs); }

    int32 GetUndiscoveredBugsCount() const { return UndiscoveredBugsCount; }

    int32 GetFoundBugsCount() const { return FoundBugsCount; }

    void SetFoundBugsCount(const int32 FoundBugs) { FoundBugsCount = ClampToZero(FoundBugs); }

    int32 GetDeveloperStuckHours() const { return DeveloperStuckHours; }

    void DecrementDeveloperStuckHours() { DeveloperStuckHours--; }

    void SetDeveloperStuckHours(const int32 Hours);

    int32 GetMaxDeveloperStuckHours() const { return MaxDeveloperStuckHours; }

    void SetHasAlreadyStuckOnce() { HasAlreadyStuckOnce = true; }

    bool GetHasAlreadyStuckOnce() const { return HasAlreadyStuckOnce; }

    void SetRemainingHours(const int32 Hours) { RemainingHours = ClampToZero(Hours); }

    void IncreaseRemainingHours(const int32 Hours) { SafeIncrement(RemainingHours, Hours); }

    void DecrementRemainingHours() { SafeDecrement(RemainingHours); }

    int32 GetRemainingHours() const { return RemainingHours; }

    void IncreaseAdditionalHours(const int32 Hours);

    int32 GetMaxAdditionalHours() const { return MaxAdditionalHours; }

    void SetIsTestsWritten() { IsTestsWritten = true; }

    // Только для тимлида
    void WriteTestForTask() { RemainingTestingHours = 2; IsQAInstructionsWritten = true; }

    bool GetIsTestsWritten() const { return IsTestsWritten; }

    bool GetIsQAInstructionsWritten() const { return IsQAInstructionsWritten; }

    int32 GetRemainingTestingHours() const { return RemainingTestingHours; }

    void DecrementRemainingTestingHours() { SafeDecrement(RemainingTestingHours); }

    void SetCanBackfireOnProduction() { CanBackfireOnProduction = true; }

    bool GetCanBackfireOnProduction() const { return CanBackfireOnProduction; }

    void SetIsReturningFromProduction() { IsReturningFromProduction = true; }

    bool GetIsReturningFromProduction() const { return IsReturningFromProduction; }

    void DecrementHoursToFixBugsOnProduction() { SafeDecrement(HoursToFixBugsOnProduction); }

    int32 GetHoursToFixBugsOnProduction() const { return HoursToFixBugsOnProduction; }

    FString GetTimeWhenTaskSubmitInReview() const { return TimeWhenTaskSubmitInReview; }
    
    UPROPERTY()
    TArray<EProgrammerSkillName> RequiredSkills;

private:
    FString Name = "NewTaskName";

    // Счётчик обнаруженных багов
    int32 FoundBugsCount = 0;

    // Счётчик необнаруженных багов
    int32 UndiscoveredBugsCount = 0;

    // Кол-во часов, которое будет потрачено на задачу (не учитывает AdditionalHours, DeveloperStuckHours)
    int32 RemainingHours = 0;

    // Кол-во часов, которое, как ожидается, будет потрачено на задачу
    int32 EstimatedHours = 0;

    // Кол-во часов потраченных на задачу
    int32 TimeSpentHours = 0;

    // Кол-во добавочных часов (из-за отсутствия необходимых скиллов у программиста)
    int32 AdditionalHours = 0;

    // Максимальное значение AdditionalHours для таски (для вывода в TableWidget)
    int32 MaxAdditionalHours = 0;

    // Вернулась ли таска с тестирования.
    // Если таска вернулась после тестирования и была починена, она не проходит ревью лида и тесты.
    bool IsReturnedFromTesting = false;

    // Написаны ли тесты для задачи.
    // Написать их может только тимлид для своей задачи. При написании тестов находится от 50% до 100% багов в задаче
    // По сути флаг нужен, чтобы не написать тесты к задаче дважды.
    bool IsTestsWritten = false;

    // Написаны ли инструкции для QA. Инструкции уменьшают время тестирования с 8ч. до 2ч.
    bool IsQAInstructionsWritten = false;

    // Кол-во часов до конца тестирования
    int32 RemainingTestingHours = 8;

    UPROPERTY()
    UTeammate* ResponsibleProgrammer;

    bool IsTeamLeadResponsible = false;

    int32 DeveloperStuckHours = 0;

    int32 MaxDeveloperStuckHours = 0;

    bool HasAlreadyStuckOnce = false;

    bool CanBackfireOnProduction = false;

    bool IsReturningFromProduction = false;

    int32 HoursToFixBugsOnProduction = 72;

    FString TimeWhenTaskSubmitInReview;
    
    UPROPERTY()
    ETaskStatus Status = ETaskStatus::New;

    
    // ---------- Помогаторы для сеттеров ----------

    FORCEINLINE int32 ClampToZero(int32 Value) const
    {
        return FMath::Max(0, Value);
    }

    FORCEINLINE void SafeDecrement(int32& Value, int32 Delta = 1)
    {
        Value = FMath::Max(0, Value - Delta);
    }

    FORCEINLINE void SafeIncrement(int32& Value, int32 Delta = 1)
    {
        Value = FMath::Max(0, Value + Delta);
    }
};
