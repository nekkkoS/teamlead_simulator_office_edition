// Fill out your copyright notice in the Description page of Project Settings.


#include "EndOfGameManager.h"

#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/Chat/ChatInboxCardWidget/ChatInboxCardWidget.h"
#include "teamlead_simulator/UI/AppWidgets/Chat/ChatWidget/ChatWidget.h"
#include "teamlead_simulator/UI/EndOfGameWidget/EndOfGameWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/UI/HUD/OpenChatWidget/OpenChatWidget.h"
#include "teamlead_simulator/UI/HUD/OpenTaskManagerWidget/OpenTaskManagerWidget.h"

void UEndOfGameManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Collection.InitializeDependency(UTimeManager::StaticClass());
	Collection.InitializeDependency(UTaskManager::StaticClass());
	Collection.InitializeDependency(UTeamLeadSubsystem::StaticClass());
	
	Super::Initialize(Collection);

	auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager)
	TimeManager->OnTimeChanged.AddDynamic(this, &UEndOfGameManager::OnTimeChanged);
}

void UEndOfGameManager::Deinitialize()
{
	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->OnTimeChanged.RemoveDynamic(this, &UEndOfGameManager::OnTimeChanged);
	
	Super::Deinitialize();
}

void UEndOfGameManager::OnTimeChanged()
{
	const auto* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	const auto* TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
	auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();

	check(TeamLead && TaskManager && TimeManager);

	const float Health = TeamLead->GetHealthAsNumber();
	const float Burnout = TeamLead->GetBurnoutAsNumber();
	const float CompanyStatus = TeamLead->GetCompanyStatusAsNumber();

	const int32 TotalTasks = TaskManager->GetAllTasks().Num();
	const int32 InProdTasks = TaskManager->GetTasksByStatus(ETaskStatus::InProduction).Num();
	const int32 UnfinishedTasksCount = TotalTasks - InProdTasks;
	
	if (Health <= 0)
	{
		BlockShowNewDayReminder();
		TimeManager->StopTime();
		
		UEndOfGameWidget* EndOfGameWidget = GetEndOfGameWidgetFromHUD();
		check(EndOfGameWidget);
		
		EndOfGameWidget->SetDescriptionText(
		TEXT(
			"В последние дни вы совсем погрузились в работу, игнорируя приёмы пищи и сон.\n"
			"За всем этим вы и не заметили, как кожа приобрела бледный оттенок, а под глазами появились синие мешки.\n"
			"Ваши друзья нашли вас в состоянии обморока прямо у компьютера.\n"
			"Вы отправляетесь в больницу, о работе можно забыть на следующие пару недель, не говоря уже о приближающемся дедлайне."
			)
		);
		
		const int32 DaysLeft = TimeManager->GetDaysBeforeDeadline();
		EndOfGameWidget->SetDaysBeforeDeadlineText(DaysLeft);
		EndOfGameWidget->SetTasksCompletedText(InProdTasks, TotalTasks);
		EndOfGameWidget->SetTipText(TEXT("Не забывайте хорошо кушать и высыпаться."));
		EndOfGameWidget->SetShowTipText(true);
		EndOfGameWidget->SetGifImage(EGameOverReason::Health);
		EndOfGameWidget->SetVisibility(ESlateVisibility::Visible);
		BlurOnAndBlockClickOnBackGroundBtn();
		HideAppWidgets();
		return;
	}

	if (Burnout >= 100)
	{
		BlockShowNewDayReminder();
		TimeManager->StopTime();
		
		UEndOfGameWidget* EndOfGameWidget = GetEndOfGameWidgetFromHUD();
		check(EndOfGameWidget);

		EndOfGameWidget->SetDescriptionText(
			TEXT(
				"Вы уже и забыли, что такое отдых. Закрывая задачу за задачей, вы не заметили, "
				"как всё свободное время превратилось в рабочее.\n"
				"В какой-то момент внутри вас что-то щёлкнуло. Зачем вам вообще всё это? "
				"К чему все эти старания? Куда я двигаюсь?\n"
				"\"А пропади оно всё пропадом! К чёрту работу, к чёрту дедлайн — мне уже всё равно!\", "
				"подумали вы и купили авиабилет в Тайланд.\n"
				"Выгорание — это вам не шутки."
				)
		);
		
		const int32 DaysLeft = TimeManager->GetDaysBeforeDeadline();
		EndOfGameWidget->SetDaysBeforeDeadlineText(DaysLeft);
		EndOfGameWidget->SetTasksCompletedText(InProdTasks, TotalTasks);
		EndOfGameWidget->SetTipText(TEXT("Меньше работайте в нерабочее время, в том числе в выходные!"));
		EndOfGameWidget->SetShowTipText(true);
		EndOfGameWidget->SetGifImage(EGameOverReason::BurnOut);
		EndOfGameWidget->SetVisibility(ESlateVisibility::Visible);
		BlurOnAndBlockClickOnBackGroundBtn();
		HideAppWidgets();
		return;
	}

	if (CompanyStatus <= 0)
	{
		BlockShowNewDayReminder();
		TimeManager->StopTime();
		
		UEndOfGameWidget* EndOfGameWidget = GetEndOfGameWidgetFromHUD();
		check(EndOfGameWidget);

		EndOfGameWidget->SetDescriptionText(
			TEXT(
				"Внезапно вы обнаружили, что не можете подключиться к гиту.\n"
				"В сотый раз введя пароль, вы попытались вернуться к работе.\n"
				"Но сервис всё отрицал легитимность пользователя и продолжал показывать \"User not found\" "
				"при каждой неудачной попытке входа.\n"
				"Раздражённо вздохнув, вы открываете почту.\n"
				"Тема последнего письма: \"Увольнение за неисполнение служебных обязанностей.\""
				)
			);
		
		const int32 DaysLeft = TimeManager->GetDaysBeforeDeadline();
		EndOfGameWidget->SetDaysBeforeDeadlineText(DaysLeft);
		EndOfGameWidget->SetTasksCompletedText(InProdTasks, TotalTasks);
		EndOfGameWidget->SetTipText(
			TEXT("Следите за посещением обязательных рабочих встреч.")
			);
		EndOfGameWidget->SetShowTipText(true);
		EndOfGameWidget->SetGifImage(EGameOverReason::CompanyStatus);
		EndOfGameWidget->SetVisibility(ESlateVisibility::Visible);
		BlurOnAndBlockClickOnBackGroundBtn();
		HideAppWidgets();
		return;
	}

	// Дедлайн, но задачи не готовы
	if (TimeManager->GetDaysBeforeDeadline() == 0 && UnfinishedTasksCount > 0)
	{
		BlockShowNewDayReminder();
		TimeManager->StopTime();
		
		UEndOfGameWidget* EndOfGameWidget = GetEndOfGameWidgetFromHUD();
		check(EndOfGameWidget);

		EndOfGameWidget->SetDescriptionText(
		TEXT(
			"Пытаясь запушить задачу, вы сталкиваетесь с отказом в доступе.\n"
			"Раз попытка, два, десять — Git упрямо твердит: \"Access denied\". "
			"Вы тянетесь написать администраторам, но замечаете письмо с пометкой \"Срочно\".\n"
			"Тема: \"Расторжение трудового договора...\"\n"
			"Вот и всё."
			)
		);
		
		const int32 DaysLeft = TimeManager->GetDaysBeforeDeadline();
		EndOfGameWidget->SetDaysBeforeDeadlineText(DaysLeft);
		EndOfGameWidget->SetTasksCompletedText(InProdTasks, TotalTasks);
		EndOfGameWidget->SetTipText(
			TEXT("Старайтесь более оптимально распределять ваши силы и время, а также более эффективно управлять командой.")
			);
		EndOfGameWidget->SetShowTipText(true);
		EndOfGameWidget->SetGifImage(EGameOverReason::Deadline);
		EndOfGameWidget->SetVisibility(ESlateVisibility::Visible);
		BlurOnAndBlockClickOnBackGroundBtn();
		HideAppWidgets();
		return;
	}

	// Все задачи выполнены
	if (UnfinishedTasksCount == 0)
	{
		BlockShowNewDayReminder();
		TimeManager->StopTime();
		
		UEndOfGameWidget* EndOfGameWidget = GetEndOfGameWidgetFromHUD();
		check(EndOfGameWidget);

		EndOfGameWidget->SetDescriptionText(
			TEXT(
				"День за днём, неделя за неделей — дедлайн подбирался всё ближе.\n"
				"Задачка за задачкой уходили в релиз и вы едва успели заметить, как закончился беклог.\n"
				"Вы сделали это! Дедлайн побеждён!"
				)
		);
		
		const int32 DaysLeft = TimeManager->GetDaysBeforeDeadline();
		EndOfGameWidget->SetDaysBeforeDeadlineText(DaysLeft);
		EndOfGameWidget->SetTasksCompletedText(InProdTasks, TotalTasks);
		EndOfGameWidget->SetShowTipText(false);
		EndOfGameWidget->SetGifImage(EGameOverReason::Win);
		EndOfGameWidget->SetVisibility(ESlateVisibility::Visible);
		BlurOnAndBlockClickOnBackGroundBtn();
		HideAppWidgets();
		return;
	}
}

UEndOfGameWidget* UEndOfGameManager::GetEndOfGameWidgetFromHUD() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return nullptr;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return nullptr;

	const UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return nullptr;
	return HUDWidget->EndOfGameWidget;
}

void UEndOfGameManager::BlurOnAndBlockClickOnBackGroundBtn() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOn();
	HUDWidget->BlockClickOnBackGroundBtn();
}

void UEndOfGameManager::BlurOffAndUnlockClickOnBackGroundBtn() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOff();
	HUDWidget->UnlockClickOnBackGroundBtn();
}

void UEndOfGameManager::BlockShowNewDayReminder() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlockShowNewDayReminder();
}

void UEndOfGameManager::UnlockShowNewDayReminder() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->UnlockShowNewDayReminder();
}

void UEndOfGameManager::UpdateHUDWidgetReminders() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->WBP_OpenTaskManager->SetReminderVisible(false);
	HUDWidget->WBP_OpenChat->SetUnreadCount(0);
	HUDWidget->Chat->WBP_ChatInboxCard1->SetUnreadMessagesCounter(0);
	HUDWidget->Chat->WBP_ChatInboxCard2->SetUnreadMessagesCounter(0);
	HUDWidget->Chat->WBP_ChatInboxCard3->SetUnreadMessagesCounter(0);
}

void UEndOfGameManager::HideAppWidgets() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->ToggleWidget(nullptr);
}

void UEndOfGameManager::ResetToInitialState_Implementation()
{
	BlurOffAndUnlockClickOnBackGroundBtn();
	UnlockShowNewDayReminder();
	UpdateHUDWidgetReminders();

	UEndOfGameWidget* EndOfGameWidget = GetEndOfGameWidgetFromHUD();
	check(EndOfGameWidget);
	EndOfGameWidget->SetVisibility(ESlateVisibility::Collapsed);
}
