// Fill out your copyright notice in the Description page of Project Settings.


#include "TaskManager.h"

#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"

void UTaskManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Super::Initialize(Collection);

	CreateTasks();
}

void UTaskManager::CreateTask(const FString& Name, const int32 EstimatedHours,
                              const TArray<EProgrammerSkillName>& InRequiredSkills)
{
	UTask* Task = NewObject<UTask>(this);
	Task->Init(Name, EstimatedHours, InRequiredSkills);
	TaskArray.Add(Task);
}

TArray<UTask*> UTaskManager::GetTasksByStatus(const ETaskStatus Status) const
{
	TArray<UTask*> Result;
	for (UTask* Task : TaskArray)
	{
		if (Task && Task->GetStatus() == Status)
		{
			Result.Add(Task);
		}
	}
	return Result;
}

void UTaskManager::CreateTasks()
{
	// ---------- Core / UE / C++ (≈45h) ----------
    CreateTask(TEXT("Реализовать базовый игровой цикл"), 8,
        { EProgrammerSkillName::Cpp, EProgrammerSkillName::UE });

    CreateTask(TEXT("Интеграция C++ логики с Blueprints"), 6,
        { EProgrammerSkillName::Cpp, EProgrammerSkillName::Blueprint });

    CreateTask(TEXT("Система сохранения и загрузки прогресса"), 7,
        { EProgrammerSkillName::Cpp, EProgrammerSkillName::UE, EProgrammerSkillName::Blueprint });

    CreateTask(TEXT("Система игровых событий и триггеров"), 6,
        { EProgrammerSkillName::UE, EProgrammerSkillName::Blueprint });

    CreateTask(TEXT("Оптимизация производительности проекта"), 6,
        { EProgrammerSkillName::Cpp, EProgrammerSkillName::UE });

    CreateTask(TEXT("Рефакторинг и стабилизация кода"), 5,
        { EProgrammerSkillName::Cpp, EProgrammerSkillName::UE });

    CreateTask(TEXT("Подготовка проекта к масштабированию"), 7,
        { EProgrammerSkillName::UE, EProgrammerSkillName::Blueprint });


    // ---------- Gameplay / AI / Animation / Design (≈35h) ----------
    CreateTask(TEXT("Разработка боевой механики персонажа"), 7,
        { EProgrammerSkillName::GameDesign, EProgrammerSkillName::Cpp });

    CreateTask(TEXT("Настройка поведения AI противников"), 8,
        { EProgrammerSkillName::AI, EProgrammerSkillName::GameDesign });

    CreateTask(TEXT("AI логика боя и патрулирования"), 6,
        { EProgrammerSkillName::AI, EProgrammerSkillName::UE });

    CreateTask(TEXT("Анимации персонажа (движение и атака)"), 6,
        { EProgrammerSkillName::Animation, EProgrammerSkillName::Art3D });

    CreateTask(TEXT("Связь анимаций с геймплеем"), 4,
        { EProgrammerSkillName::Animation, EProgrammerSkillName::Cpp });

    CreateTask(TEXT("Баланс сложности и поведения врагов"), 4,
        { EProgrammerSkillName::GameDesign, EProgrammerSkillName::AI });


    // ---------- Art / Shader / Lighting / VFX (≈30h) ----------
    CreateTask(TEXT("Создание 3D ассетов окружения"), 7,
        { EProgrammerSkillName::Art3D, EProgrammerSkillName::LevelDesign });

    CreateTask(TEXT("Создание 2D ассетов и иконок"), 4,
        { EProgrammerSkillName::Art2D, EProgrammerSkillName::GameDesign });

    CreateTask(TEXT("Настройка освещения уровней"), 6,
        { EProgrammerSkillName::Lighting, EProgrammerSkillName::LevelDesign });

    CreateTask(TEXT("Разработка шейдеров материалов"), 5,
        { EProgrammerSkillName::Shader, EProgrammerSkillName::Art3D });

    CreateTask(TEXT("Визуальные эффекты атак и способностей"), 5,
        { EProgrammerSkillName::VFX, EProgrammerSkillName::Shader });

    CreateTask(TEXT("Полировка визуального стиля уровней"), 3,
        { EProgrammerSkillName::Lighting, EProgrammerSkillName::VFX });


    // ---------- Level Design (≈10h) ----------
    CreateTask(TEXT("Проектирование структуры игровых уровней"), 5,
        { EProgrammerSkillName::LevelDesign, EProgrammerSkillName::GameDesign });

    CreateTask(TEXT("Расстановка врагов и объектов"), 5,
        { EProgrammerSkillName::LevelDesign, EProgrammerSkillName::AI });


    // ---------- Multiplayer (≈20h) ----------
    CreateTask(TEXT("Сетевое передвижение персонажей"), 6,
        { EProgrammerSkillName::Multiplayer, EProgrammerSkillName::Cpp });

    CreateTask(TEXT("Синхронизация игровых событий"), 5,
        { EProgrammerSkillName::Multiplayer, EProgrammerSkillName::UE });

    CreateTask(TEXT("Сетевое взаимодействие игроков"), 5,
        { EProgrammerSkillName::Multiplayer, EProgrammerSkillName::GameDesign });

    CreateTask(TEXT("Тестирование и полировка мультиплеера"), 4,
        { EProgrammerSkillName::Multiplayer, EProgrammerSkillName::UE });

    
	ShuffleTasks();
}

void UTaskManager::ShuffleTasks()
{
	const int32 NumTasks = TaskArray.Num();
	for (int32 i = 0; i < NumTasks - 1; ++i)
	{
		int32 SwapIndex = FMath::RandRange(i, NumTasks - 1);
		if (i != SwapIndex)
			TaskArray.Swap(i, SwapIndex);
	}
}

void UTaskManager::ResetToInitialState_Implementation()
{
	TaskArray.Empty();
	CreateTasks();
}
