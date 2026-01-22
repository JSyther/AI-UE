#include "Character/AICharacterModule.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/GameplayManager.h"
#include "Components/WidgetComponent.h"
#include "UI/Widget/HeadsUpUserWidget.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AIPerceptionComponent.h"
#include "NavigationSystem.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"


#pragma region Constructor

AAICharacterModule::AAICharacterModule()
{
PrimaryActorTick.bCanEverTick = true;

// Create Headsup Widget Component
CreateHeadsupWidgetComponent();

CharacterManager->SetCharacterState(ECharacterState::Idle);
CharacterManager->SetCharacterType(ECharacterType::AI);
CharacterManager->SetTitle("AI Unit");
CharacterManager->SetDescription("Autonomous robotic unit designed for various tasks.");

OnAIStateChanged.AddDynamic(this, &AAICharacterModule::BindOnAIStateChanged);

AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
check(SightConfig);	check(AIPerception); check(HearingConfig);

SightConfig->SightRadius = AIData.GetRandomSightRadius();
SightConfig->LoseSightRadius = AIData.GetRandomSightRadius() + 200.0f;
SightConfig->PeripheralVisionAngleDegrees = AIData.GetSightAngleDegrees();
SightConfig->SetMaxAge(3.0f);

SightConfig->DetectionByAffiliation.bDetectEnemies = true;
SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
SightConfig->DetectionByAffiliation.bDetectFriendlies = false;

HearingConfig->HearingRange = AIData.GetHearingRadius();
HearingConfig->SetMaxAge(2.5f);

AIPerception->ConfigureSense(*SightConfig);
AIPerception->ConfigureSense(*HearingConfig);

AIPerception->SetDominantSense(UAISense_Sight::StaticClass());
}

#pragma endregion

#pragma region Beginplay

void AAICharacterModule::BeginPlay()
{
Super::BeginPlay();

// Initialize Headsup Widget
InitializeHeadsupWidget();

CharacterManager->OnHealthAttributeChanged.AddDynamic(this, &AAICharacterModule::UpdateHUDHealth);
CharacterManager->OnShieldAttributeChanged.AddDynamic(this, &AAICharacterModule::UpdateHUDShield);
CharacterManager->OnEnergyAttributeChanged.AddDynamic(this, &AAICharacterModule::UpdateHUDEnergy);
CharacterManager->OnCharacterTitleChanged.AddDynamic(this, &AAICharacterModule::UpdateHUDName);

// Initialize Primary Attributes
auto HealthModule = CharacterManager->GetPrimaryAttributeModuleByType(EPrimaryAttributeType::Health);
auto ShieldModule = CharacterManager->GetPrimaryAttributeModuleByType(EPrimaryAttributeType::Shield);
auto EnergyModule = CharacterManager->GetPrimaryAttributeModuleByType(EPrimaryAttributeType::Energy);

// Set initial values in Character Manager
CharacterManager->SetPrimaryAttributeValueByType(EPrimaryAttributeType::Health, HealthModule.GetMinimumValue(), HealthModule.GetMaximumValue(), HealthModule.GetCurrentValue());
CharacterManager->SetPrimaryAttributeValueByType(EPrimaryAttributeType::Shield, ShieldModule.GetMinimumValue(), ShieldModule.GetMaximumValue(), ShieldModule.GetCurrentValue());
CharacterManager->SetPrimaryAttributeValueByType(EPrimaryAttributeType::Energy, EnergyModule.GetMinimumValue(), EnergyModule.GetMaximumValue(), EnergyModule.GetCurrentValue());

// Set visibility of progress bars based on available attributes
bool bHasHealth = CharacterManager->HasPrimaryAttributeValue(EPrimaryAttributeType::Health);
bool bHasShield = CharacterManager->HasPrimaryAttributeValue(EPrimaryAttributeType::Shield);
bool bHasEnergy = CharacterManager->HasPrimaryAttributeValue(EPrimaryAttributeType::Energy);

// Update Headsup Widget visibility
HeadsupWidget->SetVisibilityProgressBar(bHasHealth, bHasShield, bHasEnergy);

// Generate Random Name
FAINameGenerator NameGen;
FString RandomName = NameGen.GetRandomName();
CharacterManager->SetTitle(RandomName);
UpdateHUDName(RandomName);


// Set Initial Patrol Location
AIData.InitialPatrolLocation = GetActorLocation();

// Start in Idle State
SwitchAIState(EAIState::Idle);

// Bind Perception Updated Delegate
AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AAICharacterModule::OnTargetPerceptionUpdated);
}

#pragma endregion

#pragma region Tick

void AAICharacterModule::Tick(float DeltaTime)
{
Super::Tick(DeltaTime);

// Update AI State
UpdateAIState();
}

#pragma endregion

#pragma region Noise 

void AAICharacterModule::ReportNoise(const FVector& NoiseLocation)
{
if(FVector::DistSquared(GetActorLocation(), NoiseLocation) > FMath::Square(AIData.GetHearingRadius()))
{
return;
}

AIData.SetLastKnownTargetLocation(NoiseLocation);
SwitchAIState(EAIState::Investigate);
}

#pragma endregion

#pragma region State

void AAICharacterModule::BindOnAIStateChanged(EAIState NewState)
{
switch (NewState)
{
case EAIState::Idle:
{
break;
}

case EAIState::Patrol:
{
break;
}

case EAIState::Suspicion:
{
EnterSuspicionState();
break;
}

case EAIState::Alert:
{
EnterAlertState();
break;
}

case EAIState::Chase:
{
EnterChaseState();
break;
}

case EAIState::Attack:
{
EnterAttackState();
break;
}

case EAIState::Dead:
{
EnterDeathState();
break;
}

case EAIState::Dodge:
{
EnterDodgeState();
break;
}

case EAIState::Mock:
{
EnterMockState();
break;
}
}
}

#pragma endregion

#pragma region Sight

void AAICharacterModule::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
check(Actor);
APawn* SeenPawn = Cast<APawn>(Actor);
check(SeenPawn);


// Process the sight stimulus
HandleSightStimulus(SeenPawn, Stimulus);
}

void AAICharacterModule::HandleSightStimulus(APawn* TargetPawn, const FAIStimulus& Stimulus)
{
check(TargetPawn);

// Current AI State 
const EAIState CurrentState = AIData.GetCurrentAIState();


bool bUnableStates = 
CurrentState == EAIState::Dead || CurrentState == EAIState::Dodge ||
CurrentState == EAIState::Mock || CurrentState == EAIState::Investigate ||
CurrentState == EAIState::Attack;

// Cannot process sight in these states
if (bUnableStates)
{
return;
}

// ===== SIGHT ACQUIRED =====
if (Stimulus.WasSuccessfullySensed())
{
AIData.SetTarget(TargetPawn);
AIData.SetLastKnownTargetLocation(TargetPawn->GetActorLocation());

// First Contact 
if ((CurrentState == EAIState::Idle || CurrentState == EAIState::Patrol || CurrentState == EAIState::Suspicion) && (CurrentState != EAIState::Alert))
{
SwitchAIState(EAIState::Alert);
return;
}
}

// Debugging Target Perception Update
bool bDebugTargetPercetionUpdate = true;
if (bDebugTargetPercetionUpdate)
{
// Draw Debug Sphere at Stimulus Location
DrawDebugSphere
(
GetWorld(),
Stimulus.StimulusLocation,
30.0f,
12,
FColor::Red,
false,
2.0f
);
}

// We lost THIS target
const bool bStillInSight = IsTargetInSight(TargetPawn);

// Debugging Sight Lost
if (bStillInSight)
{
// Perception lost but real sight still valid
AIData.SetLastKnownTargetLocation(TargetPawn->GetActorLocation());
return;
}

AIData.SetLastKnownTargetLocation(TargetPawn->GetActorLocation());
AIData.SetTarget(nullptr);
}

bool AAICharacterModule::IsTargetInSight(const APawn* TargetPawn) const
{
if (!TargetPawn)
{
return false;
}

UWorld* World = GetWorld();
if (!World)
{
return false;
}

const FVector EyeLocation = GetPawnViewLocation();
const FVector TargetLocation = TargetPawn->GetActorLocation();

// ----------------
// Distance check
// ----------------
const float SightRadiusSq = FMath::Square(AIData.GetSightRadius());
if (FVector::DistSquared(EyeLocation, TargetLocation) > SightRadiusSq)
{
return false;
}

// ----------------
// FOV check
// ----------------
const FVector ToTarget = (TargetLocation - EyeLocation).GetSafeNormal();
const float Dot = FVector::DotProduct(GetActorForwardVector(), ToTarget);

const float CosHalfFOV = FMath::Cos(FMath::DegreesToRadians(AIData.GetSightAngleDegrees() * 0.5f));
if (Dot < CosHalfFOV)
{
return false;
}

// ----------------
// Line of sight
// ----------------
FHitResult Hit;
FCollisionQueryParams Params(SCENE_QUERY_STAT(AISight), false);
Params.AddIgnoredActor(this);

const bool bHit = World->LineTraceSingleByChannel(
Hit,
EyeLocation,
TargetLocation,
ECC_Visibility,
Params
);

if (!bHit)
{
return false;
}

return Hit.GetActor() == TargetPawn;
}

#pragma endregion

#pragma region Update

void AAICharacterModule::EnableUpdateState(EAIState State)
{
switch (State)
{
case EAIState::Idle:		EnableIdleUpdate();			break;
case EAIState::Patrol:		EnablePatrolUpdate();		break;
case EAIState::Suspicion:	EnableSuspicionUpdate();	break;
case EAIState::Alert:		EnableAlertUpdate();		break;
case EAIState::Chase:		EnableChaseUpdate();		break;
case EAIState::Investigate:	EnableInvestigateUpdate();	break;
case EAIState::Attack:		EnableAttackUpdate();		break;
case EAIState::Dodge:		EnableDodgeUpdate();		break;
case EAIState::Mock:		EnableMockUpdate();			break;
case EAIState::Dead:		EnableDeathUpdate();		break;
default: break;
}
}

void AAICharacterModule::DisableUpdateState()
{
DisableIdleUpdate();
DisablePatrolUpdate();
DisableSuspicionUpdate();
DisableAlertUpdate();
DisableChaseUpdate();
DisableAttackUpdate();
DisableInvestigateUpdate();
DisableDodgeUpdate();
DisableMockUpdate();
DisableDeathUpdate();
}

#pragma endregion

#pragma region Headsup

void AAICharacterModule::CreateHeadsupWidgetComponent()
{
// Create Headsup Widget Component
HeadsupWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HeadsupWidgetComponent"));
check(HeadsupWidgetComponent);

// Attach to Character Mesh
HeadsupWidgetComponent->SetupAttachment(CharacterMesh);
HeadsupWidgetComponent->SetDrawSize(FVector2D(200.f, 40.0f));
HeadsupWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 200.0f));
HeadsupWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);

static ConstructorHelpers::FClassFinder<UHeadsUpUserWidget>
WidgetFinder(TEXT("/Game/Blueprint/UI/Headsup/WBP_HeadsupUserWidget.WBP_HeadsupUserWidget_C"));

if (!WidgetFinder.Succeeded())
{
UE_LOG(LogTemp, Error, TEXT("Failed to find Headsup Widget Class in CharacterModule"));
return;
}

HeadsupWidgetClass = WidgetFinder.Class;
HeadsupWidgetComponent->SetWidgetClass(HeadsupWidgetClass);
}

void AAICharacterModule::InitializeHeadsupWidget()
{
// Ensure the widget component is valid
check(HeadsupWidgetComponent);

// Get the user widget object from the component
HeadsupWidget = Cast<UHeadsUpUserWidget>(HeadsupWidgetComponent->GetUserWidgetObject());
check(HeadsupWidget);

// Set the owner character module for the widget
HeadsupWidget->SetVisibility(ESlateVisibility::Visible);
}

void AAICharacterModule::SetVisiblityHeadsupWidget(bool bIsVisible)
{
if (!HeadsupWidget)
{
UE_LOG(LogTemp, Error, TEXT("HeadsupWidget is null in CharacterModule"));
return;
}

HeadsupWidget->SetVisibility(bIsVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
HeadsupWidgetComponent->SetVisibility(bIsVisible);
}

void AAICharacterModule::DestroyHeadsupWidget()
{
if (HeadsupWidgetComponent)
{
HeadsupWidgetComponent->DestroyComponent();
HeadsupWidgetComponent = nullptr;
}

HeadsupWidget = nullptr;
}

UHeadsUpUserWidget* AAICharacterModule::GetHeadsupWidget() const
{
if (!HeadsupWidget)
{
UE_LOG(LogTemp, Error, TEXT("HeadsupWidget is null in CharacterModule"));
return nullptr;
}

return HeadsupWidget;
}

void AAICharacterModule::UpdateHUDHealth(float MinHealth, float MaxHealth, float CurrentHealth)
{
if (!HeadsupWidget)
{
UE_LOG(LogTemp, Error, TEXT("HeadsupWidget is null in CharacterModule | UpdateHUDHealth"));
return;
}

HeadsupWidget->UpdateHealth(MinHealth, MaxHealth, CurrentHealth);

UE_LOG(LogTemp, Log, TEXT("HUD Health Updated: Min: %f, Max: %f, Current: %f"), MinHealth, MaxHealth, CurrentHealth);
}

void AAICharacterModule::UpdateHUDShield(float MinShield, float MaxShield, float CurrentShield)
{
if (!HeadsupWidget)
{
UE_LOG(LogTemp, Error, TEXT("HeadsupWidget is null in CharacterModule | UpdateHUDShield"));
return;
}

HeadsupWidget->UpdateShield(MinShield, MaxShield, CurrentShield);

UE_LOG(LogTemp, Log, TEXT("HUD Shield Updated: Min: %f, Max: %f, Current: %f"), MinShield, MaxShield, CurrentShield);
}

void AAICharacterModule::UpdateHUDEnergy(float MinEnergy, float MaxEnergy, float CurrentEnergy)
{
if (!HeadsupWidget)
{
UE_LOG(LogTemp, Error, TEXT("HeadsupWidget is null in CharacterModule | UpdateHUDEnergy"));
return;
}

HeadsupWidget->UpdateEnergy(MinEnergy, MaxEnergy, CurrentEnergy);

UE_LOG(LogTemp, Log, TEXT("HUD Energy Updated: Min: %f, Max: %f, Current: %f"), MinEnergy, MaxEnergy, CurrentEnergy);
}

void AAICharacterModule::UpdateHUDName(const FString& CharacterName)
{
if (!HeadsupWidget)
{
UE_LOG(LogTemp, Error, TEXT("HeadsupWidget is null in CharacterModule | UpdateHUDName"));
return;
}

HeadsupWidget->UpdateName(CharacterName);
}

void AAICharacterModule::SetVisibilityProgressBar(bool bHealth, bool bShield, bool bEnergy)
{
if (!HeadsupWidget)
{
UE_LOG(LogTemp, Error, TEXT("HeadsupWidget is null in CharacterModule | SetVisibilityProgressBar"));
return;
}

HeadsupWidget->SetVisibilityProgressBar(bHealth, bShield, bEnergy);
}

void AAICharacterModule::SwitchAIState(EAIState NewAIState)
{
AIData.SetAIState(NewAIState);

EAIState PreviousState	= AIData.GetPreviousAIState();
EAIState CurrentState	= AIData.GetCurrentAIState();


UE_LOG(LogTemp, Error, TEXT("PreviousState: %s, CurrentState: %s "), *UEnum::GetValueAsString(PreviousState), *UEnum::GetValueAsString(CurrentState));

// Exit Current State and Disable its Update
switch (PreviousState)
{
case EAIState::Idle:
{
ExitIdleState();
break;
}
case EAIState::Patrol:
{
ExitPatrolState();
break;
}
case EAIState::Suspicion:
{
ExitSuspicionState();
break;
}
case EAIState::Alert:
{
ExitAlertState();
break;
}
case EAIState::Chase:
{
ExitChaseState();
break;
}
case EAIState::Attack:
{
ExitAttackState();
break;
}
case EAIState::Dead:
{
ExitDeathState();
break;
}

case EAIState::Investigate:
{
ExitInvestigateState();
break;
}

case EAIState::Dodge:
{
ExitDodgeState();
break;
}
case EAIState::Mock:
{
ExitMockState();
break;
}
}

DisableUpdateState();

// Enter New State and Enable its Update
switch (CurrentState)
{
case EAIState::Idle:
{
EnterIdleState();
EnableUpdateState(EAIState::Idle);
break;
}
case EAIState::Patrol:
{
EnterPatrolState();
EnableUpdateState(EAIState::Patrol);
break;
}
case EAIState::Suspicion:
{
EnterSuspicionState();
EnableUpdateState(EAIState::Suspicion);
break;
}
case EAIState::Alert:
{
EnterAlertState();
EnableUpdateState(EAIState::Alert);
break;
}
case EAIState::Investigate:
{
EnterInvestigateState();
EnableUpdateState(EAIState::Investigate);
break;
}

case EAIState::Chase:
{
EnterChaseState();
EnableUpdateState(EAIState::Chase);
break;
}
case EAIState::Attack:
{
EnterAttackState();
EnableUpdateState(EAIState::Attack);
break;
}
case EAIState::Dead:
{
EnterDeathState();
EnableUpdateState(EAIState::Dead);
break;
}

case EAIState::Dodge:
{
EnterDodgeState();
EnableUpdateState(EAIState::Dodge);
break;
}
case EAIState::Mock:
{
EnterMockState();
EnableUpdateState(EAIState::Mock);
break;
}

default:
break;
}

OnAIStateChanged.Broadcast(AIData.GetCurrentAIState());
}

#pragma endregion

#pragma region Update

void AAICharacterModule::UpdateAIState()
{
switch (AIData.GetCurrentAIState())
{
case EAIState::Idle:
{
if (!AIData.IsAllowIdle()) return;
if (!IsIdleUpdateEnabled()) return;

UpdateIdleState();
break;
}

case EAIState::Patrol:
{
if (!AIData.IsAllowPatrol()) return;
if (!IsPatrolUpdateEnabled()) return;

UpdatePatrolState();
break;
}

case EAIState::Suspicion:
{
if (!AIData.IsAllowSuspicion()) return;
if (!IsSuspicionUpdateEnabled()) return;

UpdateSuspicionState();
break;
}

case EAIState::Alert:
{
if (!AIData.IsAllowAlert()) return;
if (!IsAlertUpdateEnabled()) return;

UpdateAlertState();
break;
}

case EAIState::Chase:
{
if (!AIData.IsAllowChase()) return;
if (!IsChaseUpdateEnabled()) return;

UpdateChaseState();
break;
}

case EAIState::Investigate:
{
if (!AIData.IsAllowInvestigate()) return;
if (!IsInvestigateUpdateEnabled()) return;

UpdateInvestigateState();
break;
}

case EAIState::Attack:
{
if (!AIData.IsAllowAttack()) return;
if (!IsAttackUpdateEnabled()) return;

UpdateAttackState();
break;
}

case EAIState::Dodge:
{
if (!AIData.IsAllowDodge()) return;
if (!IsDodgeUpdateEnabled()) return;


UpdateDodgeState();
break;
}

case EAIState::Mock:
{
if (!AIData.IsAllowMock()) return;
if (!IsMockUpdateEnabled()) return;


UpdateMockState();
break;
}

case EAIState::Dead:
{
if (!AIData.IsAllowDead()) return;
if (!IsDeathUpdateEnabled()) return;

UpdateDeathState();
break;
}

default:
break;
}
}

#pragma endregion

#pragma region Idle

void AAICharacterModule::EnterIdleState()
{
// 1. Stop Movement
UCharacterMovementComponent* CharMoveComp = GetCharacterMovement();
check(CharMoveComp);
CharMoveComp->MaxWalkSpeed = 0.0f;
CharMoveComp->StopMovementImmediately();

// 2. Reset Idle Duration Elapsed 
AIData.ResetIdleDurationElapsed();

// 3. Set Character State to Idle
check(CharacterManager);
CharacterManager->SetCharacterState(ECharacterState::Idle);

UE_LOG(LogTemp, Log, TEXT("[AI Idle] Entered Idle State."));
}

void AAICharacterModule::UpdateIdleState()
{
// 1. Update Idle Duration Elapsed
AIData.IdleDurationElapsed -= GetWorld()->GetDeltaSeconds();

// 2. Check if Idle Duration Elapsed
if(AIData.IsIdleDurationElapsed())
{
// Switch to Patrol State if allowed
if(AIData.IsAllowPatrol())
{
SwitchAIState(EAIState::Patrol);
return;
}

// Reset Idle Duration Elapsed
AIData.ResetIdleDurationElapsed();

}

// 3. Log Idle State
DebugTick(AIData.DebugIdleData,TEXT("Idle"),FString::Printf(TEXT("AI is in Idle State. Time Left: %.2f seconds"),	AIData.IdleDurationElapsed));
}

void AAICharacterModule::ExitIdleState()
{

}

#pragma endregion

#pragma region Patrol

void AAICharacterModule::EnterPatrolState()
{
// 1. Set Character State to Patrol
UNavigationSystemV1* NavigationSystem = UNavigationSystemV1::GetCurrent(GetWorld());
if (!NavigationSystem)
{
return;
}

FNavLocation NavLocation;
const bool bFound = NavigationSystem->GetRandomReachablePointInRadius
(
AIData.InitialPatrolLocation,
AIData.PatrolRadius,
NavLocation
);

if (!bFound)
{
UE_LOG(LogTemp, Warning, TEXT("[AI Patrol] Failed to find random reachable point for patrol."));
return;
}

AIData.TargetPatrolLocation = NavLocation.Location;


// 2. Set Movement Speed for Patrol
float CharacterMovementSpeed = 0.0f;
float WalkSpeed = CharacterManager->GetCharacterData().GetMovementData().GetWalkSpeed();
float SprintSpeed = CharacterManager->GetCharacterData().GetMovementData().GetMaxSpeed();

// Determine speed based on distance to patrol location
if(FVector::Distance(GetActorLocation(), AIData.TargetPatrolLocation) > 1000.0f)
{
CharacterMovementSpeed = SprintSpeed;
}
else
{
CharacterMovementSpeed = WalkSpeed;
}

GetCharacterMovement()->MaxWalkSpeed = CharacterMovementSpeed;

UE_LOG(LogTemp, Warning, TEXT("[AI Patrol] Entered Patrol State"));
}

void AAICharacterModule::UpdatePatrolState()
{
// Get AI Controller
AAIController* AIController = Cast<AAIController>(GetController());
if (!AIController)
{
UE_LOG(LogTemp, Error, TEXT("[AI Patrol] AIController is null."));
return;
}

// Move to Target Patrol Location
const float AcceptanceRadius = AIData.PatrolAcceptanceRadius;
const FVector TargetLocation = AIData.TargetPatrolLocation;

// Calculate Distance to Target Location
const float Distance = FVector::Distance(GetActorLocation(), TargetLocation);

// Draw Debug Sphere at Target Location
DrawDebugSphere
(
GetWorld(),
TargetLocation,
30.0f,
12,
FColor::Blue,
false,
-1.0f,
0,
2.0f
);

// Log Distance to Target Location
UE_LOG(LogTemp, Log, TEXT("[AI Patrol] Distance to Patrol Location: %.2f"), Distance);
const float ArrivalTolerance = 150.0f;
// Check if Reached Target Location
if(Distance <= AcceptanceRadius + ArrivalTolerance)
{
UE_LOG(LogTemp, Log, TEXT("[AI Patrol] Reached Patrol Location."));
SwitchAIState(EAIState::Idle);
return;
}

UPathFollowingComponent* PathFollowingComponent = AIController->GetPathFollowingComponent();
if(!PathFollowingComponent || PathFollowingComponent->GetStatus() != EPathFollowingStatus::Moving)
{
AIController->MoveToLocation(AIData.TargetPatrolLocation, AcceptanceRadius,	true, true,	false,	true);
}
}

void AAICharacterModule::ExitPatrolState()
{

}

#pragma endregion

#pragma region Suspicion

void AAICharacterModule::EnterSuspicionState()
{
AIData.SuspicionDuration = AIData.GetRandomSuspicionDuration();
AIData.UnsuspicionDistance = AIData.GetRandomUnsuspicionDistance();
}

void AAICharacterModule::UpdateSuspicionState()
{
if (!AIData.GetTarget())
{
return;
}

const FVector MyLocation = GetActorLocation();
const FVector TargetLocation = AIData.GetTarget()->GetActorLocation();

FVector Direction = TargetLocation - MyLocation;
Direction.Z = 0.0f; // Ignore vertical difference for rotation

if (Direction.IsNearlyZero())
{
return;
}

const FRotator TargetRotation = Direction.Rotation();
const FRotator NewRotation(0.0f, TargetRotation.Yaw, 0.0f);

SetActorRotation(NewRotation);


float Distance = FVector::Dist(MyLocation, TargetLocation);

if (Distance > AIData.GetRandomUnsuspicionDistance())
{
SwitchAIState(EAIState::Alert);
return;
}
else
{
AIData.SuspicionDuration -= GetWorld()->GetDeltaSeconds();
if (AIData.SuspicionDuration <= 0.0f)
{
SwitchAIState(EAIState::Chase);
return;
}
}

UE_LOG(LogTemp, Log, TEXT("AI is in Suspicion State. Time Left: %.2f seconds"), AIData.SuspicionDuration);
UE_LOG(LogTemp, Log, TEXT("Distance to Target: %.2f units"), Distance);
}

void AAICharacterModule::ExitSuspicionState()
{

}

#pragma endregion

#pragma region Alert

void AAICharacterModule::EnterAlertState()
{
// 1. Reset Alert Duration Elapsed and Initialize Random Duration
AIData.ResetAlertDuration();
AIData.InitializeAlertRandomDuration();

// 2. Stop AI movement
if (AAIController* AIController = Cast<AAIController>(GetController()))
{
AIController->StopMovement();
}

if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
{
MoveComp->StopMovementImmediately();
MoveComp->Velocity = FVector::ZeroVector;
}

UE_LOG(LogTemp, Log, TEXT("AI has entered Alert State."));
}

void AAICharacterModule::UpdateAlertState()
{
APawn* Target = AIData.GetTarget();


// 1. If there is no available target, switch to Investigate state
if (!Target)
{
SwitchAIState(EAIState::Investigate);
return;
}

// 2. Rotate towards the target
const FVector EyeLocation = GetPawnViewLocation();
const FVector TargetLocation = Target->GetActorLocation();

FVector LookDir = TargetLocation - EyeLocation;
LookDir.Z = 0.0f;

if (!LookDir.IsNearlyZero())
{
const FRotator DesiredRotation = LookDir.Rotation();
const FRotator CurrentRotation = GetActorRotation();

const float RotationSpeed = 6.0f; // alert turn speed
const float DeltaTime = GetWorld()->GetDeltaSeconds();

const FRotator NewRotation = FMath::RInterpTo(
CurrentRotation,
FRotator(0.f, DesiredRotation.Yaw, 0.f),
DeltaTime,
RotationSpeed
);

SetActorRotation(NewRotation);
}

// 3. Calculate Distance to Target
FVector ActorLocation = GetActorLocation();
float Distance = FVector::Dist(ActorLocation, TargetLocation);

// 4. Check if Target is beyond UnAlert Distance
float UnAlertDistance = AIData.GetUnAlertDistance();
if (Distance >= UnAlertDistance)
{
AIData.SetLastKnownTargetLocation(TargetLocation);
SwitchAIState(EAIState::Investigate);
return;
}

// 5. Update Alert Duration Elapsed
AIData.IncreaseAlertDurationElapsed(GetWorld()->GetDeltaSeconds());
if (AIData.GetAlertDurationElapsed() >= AIData.GetRandomAlertDuration())
{
SwitchAIState(EAIState::Chase);
return;
}
}

void AAICharacterModule::ExitAlertState()
{

}

#pragma endregion

#pragma region Chase

void AAICharacterModule::EnterChaseState()
{
check(CharacterManager);
float MaxSpeed = CharacterManager->GetCharacterData().GetMovementData().GetMaxSpeed();
GetCharacterMovement()->MaxWalkSpeed = MaxSpeed;

// TODO: Play Sound or UI notification for chase
}

void AAICharacterModule::UpdateChaseState()
{
if (!AIData.GetTarget())
{
#if WITH_EDITOR
UE_LOG(LogTemp, Warning, TEXT("[AI Chase] No target available, switching to Idle state."));
#endif

SwitchAIState(EAIState::Idle);
return;
}

// Check distance to target
const FVector MyLocation = GetActorLocation();
const FVector TargetLocation = AIData.GetTarget()->GetTargetLocation();

// Distance to Target
const float Distance = FVector::Distance(MyLocation, TargetLocation);

if (Distance > AIData.ChaseLoseDistance)
{
// Target escaped
AIData.SetLastKnownTargetLocation(TargetLocation);
AIData.InvestigateLocation = AIData.GetLastKnownTargetLocation();
AIData.SetTarget(nullptr);
SwitchAIState(EAIState::Investigate);
return;
}


// Direction to Target
const FVector Direction = (TargetLocation - MyLocation).GetSafeNormal2D();

AddMovementInput(Direction, 1.0f);

// Rotate toward target (optional but recommended)
const FRotator LookRotation = FRotationMatrix::MakeFromX(Direction).Rotator();
SetActorRotation(FMath::RInterpTo
(
GetActorRotation(),
LookRotation,
GetWorld()->GetDeltaSeconds(),
AIData.ChaseRotationInterpSpeed
));

// Optional: attack range check
if (Distance <= AIData.ChaseToAttackDistance)
{
SwitchAIState(EAIState::Attack);
return;
}

UE_LOG(LogTemp, Log, TEXT("AI is in Chase State. Distance to Target: %.2f units"), Distance);
}

void AAICharacterModule::ExitChaseState()
{

}

#pragma endregion

#pragma region Attack

void AAICharacterModule::EnterAttackState()
{
check(CharacterManager);

// Check Energy
const float Energy = CharacterManager->GetPrimaryAttributeCurrentValueByType(EPrimaryAttributeType::Energy);

// Combat Strike
if (AIData.IsCombatStrikeEnabled())
{
// Get Combat Strike Ability Module
const FCharacterAbilityModule Ability = CharacterManager->GetCharacterAbilityModuleByType(ECharacterAbilityType::CombatStrike);

// Get Random Cost
const float Cost = Ability.GetRandomCost();

// Check if enough energy
if (Energy >= Cost)
{
ExecuteCombatStrike();
}
}

// Laser Pulse
if (AIData.IsLaserPulseEnabled())
{
// Get Laser Pulse Ability Module
const FCharacterAbilityModule Ability = CharacterManager->GetCharacterAbilityModuleByType(ECharacterAbilityType::LaserPulse);

// Get Random Cost
const float Cost = Ability.GetRandomCost();

// Check if enough energy
if (Energy >= Cost)
{
ExecuteLaserPulse();
}
}
}

void AAICharacterModule::UpdateAttackState()
{
// 1. Check if target is in sight
if (AIData.GetTarget() == nullptr)
{
SwitchAIState(EAIState::Investigate);
return;
}

// Check distance to target if it is not in the range
float Distance = FVector::Distance(GetActorLocation(), AIData.GetLastKnownTargetLocation());

// Target moved out of attack range
if (Distance > AIData.ChaseToAttackDistance)
{
SwitchAIState(EAIState::Chase);
return;
}
}

void AAICharacterModule::ExitAttackState()
{

}

#pragma endregion

#pragma region Investigate

void AAICharacterModule::EnterInvestigateState()
{
UCharacterMovementComponent* CharMoveComp = GetCharacterMovement();
check(CharMoveComp);
check(CharacterManager);

CharMoveComp->MaxWalkSpeed = CharacterManager->GetCharacterData().GetMovementData().GetMaxSpeed() * 0.65f;

AAIController* AIController = Cast<AAIController>(GetController());
if (!AIController) return;

AIController->StopMovement();

AIData.bInvestigateMoveStarted = false;

FNavLocation ProjectedLocation;
UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
if (!NavSys || !NavSys->ProjectPointToNavigation(
AIData.GetLastKnownTargetLocation(),
ProjectedLocation))
{
return;
}

const FVector Dest = ProjectedLocation.Location;

if (FVector::DistSquared(GetActorLocation(), Dest) <= FMath::Square(120.0f))
{
return;
}

AIData.InvestigateLocation = Dest;
AIController->MoveToLocation(Dest, 120.0f);
}

void AAICharacterModule::UpdateInvestigateState()
{
// Get AI Controller
AAIController* AIController = Cast<AAIController>(GetController());
if (!AIController)
{
UE_LOG(LogTemp, Error, TEXT("[AI Patrol] AIController is null."));
return;
}

// Move to Target Patrol Location
const float AcceptanceRadius = 150.0f;

FVector ActorLocation = GetActorLocation();
FVector InvestigateLocation = AIData.InvestigateLocation;

// Calculate Distance to Target Location
const float Distance = FVector::Distance(ActorLocation, InvestigateLocation);

// Draw Debug Sphere at Target Location
DrawDebugSphere
(
GetWorld(),
InvestigateLocation,
30.0f,
12,
FColor::Blue,
false,
-1.0f,
0,
2.0f
);

UPathFollowingComponent* PathFollowingComponent = AIController->GetPathFollowingComponent();
if (!PathFollowingComponent || PathFollowingComponent->GetStatus() != EPathFollowingStatus::Moving)
{
AIController->MoveToLocation(InvestigateLocation, AcceptanceRadius, true, true, false, true);
}

DebugTick(AIData.DebugInvestigateData, TEXT("Investigate"), FString::Printf(TEXT("AI is investigating location. Distance to Location: %.2f"), Distance));

//// Log Distance to Target Location
//UE_LOG(LogTemp, Log, TEXT("[AI Patrol] Distance to Patrol Location: %.2f"), Distance);
//const float ArrivalTolerance = 150.0f;
//// Check if Reached Target Location
//if (Distance <= AcceptanceRadius + ArrivalTolerance)
//{
//	UE_LOG(LogTemp, Log, TEXT("[AI Patrol] Reached Patrol Location."));
//	SwitchAIState(EAIState::Idle);
//	return;
//}
}

void AAICharacterModule::ExitInvestigateState()
{
if (AAIController* AIController = Cast<AAIController>(GetController()))
{
AIController->StopMovement();
}
}

#pragma endregion

#pragma region Dodge

void AAICharacterModule::EnterDodgeState()
{

}

void AAICharacterModule::UpdateDodgeState()
{
UE_LOG(LogTemp, Log, TEXT("AI is in Dodge State."));
}

void AAICharacterModule::ExitDodgeState()
{

}

#pragma endregion

#pragma region Mock

void AAICharacterModule::EnterMockState()
{

}

void AAICharacterModule::UpdateMockState()
{
UE_LOG(LogTemp, Log, TEXT("AI is in Mock State."));
}

void AAICharacterModule::ExitMockState()
{

}
#pragma endregion

#pragma region Dead

void AAICharacterModule::EnterDeathState()
{

}

void AAICharacterModule::UpdateDeathState()
{
UE_LOG(LogTemp, Log, TEXT("AI is in Death State."));
}

void AAICharacterModule::ExitDeathState()
{

}
#pragma endregion
