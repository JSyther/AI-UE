USTRUCT(BlueprintType)
struct FAINameGenerator
{
	GENERATED_BODY()

	static FString GetRandomName()
	{
		const TArray<FString> Names =
		{
			TEXT("AX-01"),
			TEXT("NX-7"),
			TEXT("K4-RON"),
			TEXT("VXR-9"),
			TEXT("OMEGA-3"),
			TEXT("SIG-77"),
			TEXT("AURA-X"),
			TEXT("CORE-?"),
			TEXT("UNIT-404"),
			TEXT("PROTO-6"),
			TEXT("NEON-RX"),
			TEXT("ECHO-1"),
			TEXT("VOID-AI"),
			TEXT("HEX-9"),
			TEXT("ION-MK2"),
			TEXT("NOVA-SYS"),
			TEXT("R0-BEX"),
			TEXT("CY-PHER"),
			TEXT("DRN-X"),
			TEXT("ALGO-7")
		};

		const int32 RandomIndex = FMath::RandRange(0, Names.Num() - 1);
		return Names[RandomIndex];
	}
};

USTRUCT(BlueprintType)
struct FAICharacterData
{
	GENERATED_BODY()

#pragma region State

protected:
	// Previous AI State
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EAIState PreviousAIState = EAIState::Idle;

	// Current AI State
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EAIState CurrentAIState = EAIState::Idle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowPatrol = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowSuspicion = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowHear = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowAlert = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowIdle = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowChase = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowAttack = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowInvestigate = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowDodge = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowMock = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)	
	bool bAllowDead = true;

public:
	// Get Previous AI State
	EAIState GetPreviousAIState() const
	{
		return PreviousAIState;
	}

	// Get Current AI State
	EAIState GetCurrentAIState() const
	{
		return CurrentAIState;
	}

	void SetAIState(EAIState NewState)
	{
		PreviousAIState = CurrentAIState;
		CurrentAIState = NewState;
	}

	bool IsAllowPatrol() const
	{
		return bAllowPatrol;
	}

	bool IsAllowSuspicion() const
	{
		return bAllowSuspicion;
	}

	bool IsAllowHear() const
	{
		return bAllowHear;
	}

	bool IsAllowAlert() const
	{
		return bAllowAlert;
	}

	bool IsAllowIdle() const
	{
		return bAllowIdle;
	}

	bool IsAllowChase() const
	{
		return bAllowChase;
	}

	bool IsAllowAttack() const
	{
		return bAllowAttack;
	}

	bool IsAllowInvestigate() const
	{
		return bAllowInvestigate;
	}

	bool IsAllowDodge() const
	{
		return bAllowDodge;
	}

	bool IsAllowMock() const
	{
		return bAllowMock;
	}

	bool IsAllowDead() const
	{
		return bAllowDead;
	}

#pragma endregion

#pragma region Ability

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bEnableCombatStrike = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bEnableLaserPulse = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bEnablePlasmaShield = true;

public:
	bool IsCombatStrikeEnabled() const
	{
		return bEnableCombatStrike;
	}

	bool IsLaserPulseEnabled() const
	{
		return bEnableLaserPulse;
	}

	bool IsPlasmaShieldEnabled() const
	{
		return bEnablePlasmaShield;
	}

	void SetCombatStrikeEnabled(bool bInEnable)
	{
		bEnableCombatStrike = bInEnable;
	}

	void SetLaserPulseEnabled(bool bInEnable)
	{
		bEnableLaserPulse = bInEnable;
	}

	void SetPlasmaShieldEnabled(bool bInEnable)
	{
		bEnablePlasmaShield = bInEnable;
	}

#pragma endregion

#pragma region Target

protected:
	UPROPERTY()
	TObjectPtr<APawn> PreviousTarget = nullptr;

	UPROPERTY()
	TObjectPtr<APawn> Target = nullptr;

	// Last Known Target Location
	UPROPERTY()
	FVector LastKnownTargetLocation = FVector::ZeroVector;

public:
	// Set New Target
	void SetTarget(APawn* InTarget)
	{
		PreviousTarget = Target;
		Target = InTarget;
	}

	void SetLastKnownTargetLocation(const FVector& InLocation)
	{
		LastKnownTargetLocation = InLocation;
	}

	APawn* GetTarget() const
	{
		return Target;
	}

	APawn* GetPreviousTarget() const
	{
		return PreviousTarget;
	}

	FVector GetLastKnownTargetLocation() const
	{
		return LastKnownTargetLocation;
	}

#pragma endregion

#pragma region Hearing 

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HearingRadius = 1500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HearingMemoryTime = 2.5f;

	// Timestamp of the last heard noise
	float LastHeardTimestamp = -1.0f;

	// Location of the last heard noise
	FVector LastHeardLocation = FVector::ZeroVector;

	// Instigator of the last heard noise
	APawn* LastHeardInstigator = nullptr;

public:
	// Set Hearing Radius 
	void SetHearingRadius(float InHearingRadius)
	{
		HearingRadius = InHearingRadius;
	}

	// Set Hearing Memory Time
	void SetHearingMemoryTime(float InHearingMemoryTime)
	{
		HearingMemoryTime = InHearingMemoryTime;
	}

	// Set Last Heard Timestamp
	void LastHeardTimestampUpdate(float InTimestamp)
	{
		LastHeardTimestamp = InTimestamp;
	}

	// Set Last Heard Location
	void LastHeardLocationUpdate(const FVector& InLocation)
	{
		LastHeardLocation = InLocation;
	}

	// Set Last Heard Instigator
	void LastHeardInstigatorUpdate(APawn* InInstigator)
	{
		LastHeardInstigator = InInstigator;
	}

	// Set Last Heard Location
	void SetLastHeardLocation(const FVector& InLocation)
	{
		LastHeardLocation = InLocation;
	}

	// Set Last Heard Instigator 
	void SetLastHeardInstigator(APawn* InInstigator)
	{
		LastHeardInstigator = InInstigator;
	}

	// Get Hearing Radius
	float GetHearingRadius() const
	{
		return HearingRadius;
	}

	// Get Hearing Memory Time
	float GetHearingMemoryTime() const
	{
		return HearingMemoryTime;
	}

	// Get Last Heard Timestamp
	float GetLastHeardTimestamp() const
	{
		return LastHeardTimestamp;
	}

	// Get Last Heard Location
	FVector GetLastHeardLocation() const
	{
		return LastHeardLocation;
	}

	// Get Last Heard Instigator
	APawn* GetLastHeardInstigator() const
	{
		return LastHeardInstigator;
	}

#pragma endregion

#pragma region Sight 

protected:
	// Random Sight Radius
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
	bool bRandomSightRadius = false;

	// Sight Radius
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception", meta = (EditCondition = "!bRandomSightRadius"))
	float SightRadius = 1500.f;

	// Sight Radius Range
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception", meta = (EditCondition = "bRandomSightRadius"))
	FVector2D SightRadiusRange = FVector2D(1000.f, 3000.f);

	// Random Sight Angle
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
	bool bRandomSightAngle = false;

	// Sight Angle in Degrees
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception", meta = (EditCondition = "!bRandomSightAngle"))
	float SightAngleDegrees = 60.0f;

	// Sight Angle Degrees Range
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception", meta = (EditCondition = "bRandomSightAngle"))
	FVector2D SightAngleDegreesRange = FVector2D(45.0f, 90.0f);

public:
	// Set Random Sight Angle
	void SetRandomSightRadius(bool bInRandom)
	{
		bRandomSightRadius = bInRandom;
	}

	// Set Sight Radius
	void SetSightRadius(float InSightRadius)
	{
		SightRadius = InSightRadius;
	}

	// Set Sight Radius Range
	void SetSightRadiusRange(float MinValue, float MaxValue)
	{
		SightRadiusRange = FVector2D(MinValue, MaxValue);
	}

	// Set Random Sight Angle
	void SetRandomSightAngle(bool bInRandom)
	{
		bRandomSightAngle = bInRandom;
	}

	// Set Sight Angle in Degrees
	void SetSightAngleDegrees(float InSightAngle)
	{
		SightAngleDegrees = InSightAngle;
	}

	// Set Sight Angle Degrees Range
	void SetSightAngleDegreesRange(float MinValue, float MaxValue)
	{
		SightAngleDegreesRange = FVector2D(MinValue, MaxValue);
	}

	// Get Random Sight Radius
	bool IsRandomSightRadius() const
	{
		return bRandomSightRadius;
	}

	// Get Sight Radius
	float GetSightRadius() const
	{
		return SightRadius;
	}

	// Get Sight Radius Range
	FVector2D GetSightRadiusRange() const { return SightRadiusRange; }

	// Get Random Sight Radius
	float GetRandomSightRadius() const
	{
		return FMath::FRandRange(SightRadiusRange.X, SightRadiusRange.Y);
	}

	// Get Random Sight Angle
	bool IsRandomSightAngle() const
	{
		return bRandomSightAngle;
	}

	// Get Sight Angle in Degrees
	float GetSightAngleDegrees() const
	{
		return SightAngleDegrees;
	}

	// Get Sight Angle Degrees Range
	FVector2D GetSightAngleDegreesRange() const { return SightAngleDegreesRange; }


#pragma endregion

#pragma region Idle

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Idle")
	FVector2D IdleDurationRange = FVector2D(2.0f, 5.0f);


public:
	FCharacterDebugData DebugIdleData;

	// Idle Duration Elapsed
	float IdleDurationElapsed = 0.0f;

public:
	// Set Idle Duration
	void SetIdleDurationRange(float MinValue, float MaxValue)
	{
		IdleDurationRange = FVector2D(MinValue, MaxValue);
	}

	// Get Idle Duration Range
	FVector2D GetIdleDurationRange() const
	{
		return IdleDurationRange;
	}

	// Get Random Idle Duration
	float GetRandomIdleDuration() const
	{
		return FMath::FRandRange(IdleDurationRange.X, IdleDurationRange.Y);
	}

	// Get Idle Duration Elapsed
	float GetIdleDurationElapsed() const { return IdleDurationElapsed; }

	// Reset Idle Duration Elapsed
	void ResetIdleDurationElapsed()
	{
		IdleDurationElapsed = GetRandomIdleDuration();
	}

	bool IsIdleDurationElapsed() const
	{
		return IdleDurationElapsed <= 0.0f;
	}


#pragma endregion

#pragma region Patrol

public:
	// Max Patrol Point Amount
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "AI|Patrol")
	int32 MaxPatrolPointAmount = 0;

	// Current Patrol Point Index
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "AI|Patrol")
	int32 CurrentPatrolPointIndex = 0;


	FVector InitialPatrolLocation = FVector::ZeroVector;
	FVector TargetPatrolLocation = FVector::ZeroVector;

	// Patrol Radius
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	float PatrolRadius = 2000.0f;

	// Patrol Acceptance Radius
	float PatrolAcceptanceRadius = 50.0f;


protected:
	// Patrol Duration Range
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	FVector2D PatrolDurationRange = FVector2D(5.0f, 15.0f);

public:
	// Get Max Patrol Point Amount
	int32 GetMaxPatrolPointAmount() const { return MaxPatrolPointAmount; }

	// Get Current Patrol Point Index
	int32 GetCurrentPatrolPointIndex() const { return CurrentPatrolPointIndex; }

	// Get Patrol Radius
	float GetPatrolRadius() const { return PatrolRadius; }

	// Get Patrol Duration Range
	FVector2D GetPatrolDurationRange() const {	return PatrolDurationRange;	}

	// Get Random Patrol Duration
	float GetRandomPatrolDuration() const
	{
		return FMath::FRandRange(PatrolDurationRange.X, PatrolDurationRange.Y);
	}

	// Set Max Patrol Point Amount
	void SetMaxPatrolPointAmount(int32 InMaxPatrolPointAmount)
	{
		MaxPatrolPointAmount = InMaxPatrolPointAmount;
	}

	// Set Current Patrol Point Index
	void SetCurrentPatrolPointIndex(int32 InCurrentPatrolPointIndex)
	{
		CurrentPatrolPointIndex = InCurrentPatrolPointIndex;
	}

	// Set Patrol Points
	void SetPatrolDuration(const FVector2D& InPatrolDurationRange)
	{
		PatrolDurationRange = InPatrolDurationRange;
	}

	// Set Patrol Duration Range
	void SetPatrolDurationRange(float MinValue, float MaxValue)
	{
		PatrolDurationRange = FVector2D(MinValue, MaxValue);
	}


#pragma endregion

#pragma region Chase

public:
	// Chase Movement Speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|State|Chase")
	float ChaseMovementSpeed = 400.0f;

	// Chase Lose Distance
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|State|Chase")
	float ChaseLoseDistance = 1500.0f;

	// Chase Rotation Interp Speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|State|Chase")
	float ChaseRotationInterpSpeed = 5.0f;

	// Chase Attack Range
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|State|Chase")
	float ChaseToAttackDistance = 100.0f;

#pragma endregion

#pragma region Suspicion

protected:
	// Suspicion Duration
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|State|Suspicion")
	FVector2D SuspicionDurationRange = FVector2D(0.0f, 2.0f);

	// Unsuspicion Duration
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|State|Suspicion")
	FVector2D UnsuspicionDistanceRange = FVector2D(500.0f, 1500.0f);


public:
	// Current Suspicion Duration
	float SuspicionDuration;

	// Current Unsuspicion Distance
	float UnsuspicionDistance;

public:
	// Get Suspicion Duration Range
	void SetSuspicionDuration(const FVector2D& InSuspicionDurationRange)
	{
		SuspicionDurationRange = InSuspicionDurationRange;
	}

	// Set Unsuspicion Distance Range
	void SetUnsuspicionDistance(const FVector2D& InUnsuspicionDistanceRange)
	{
		UnsuspicionDistanceRange = InUnsuspicionDistanceRange;
	}

	// Get Suspicion Duration Range
	FVector2D GetSuspicionDurationRange() const
	{
		return SuspicionDurationRange;
	}

	// Get Unsuspicion Distance Range
	FVector2D GetUnsuspicionDistanceRange() const
	{
		return UnsuspicionDistanceRange;
	}

	float GetRandomSuspicionDuration() const
	{
		return FMath::FRandRange(SuspicionDurationRange.X, SuspicionDurationRange.Y);
	}

	float GetRandomUnsuspicionDistance() const
	{
		return FMath::FRandRange(UnsuspicionDistanceRange.X, UnsuspicionDistanceRange.Y);
	}

	// Set Suspicion Duration Range
	void SetSuspicionDurationRange(float MinValue, float MaxValue)
	{
		SuspicionDurationRange = FVector2D(MinValue, MaxValue);
	}

	// Set Unsuspicion Distance Range
	void SetUnsuspicionDistanceRange(float MinValue, float MaxValue)
	{
		UnsuspicionDistanceRange = FVector2D(MinValue, MaxValue);
	}

#pragma endregion

#pragma region Investigate

public:
	FCharacterDebugData DebugInvestigateData;

	// Investigate Movement Speed
	bool bInvestigateMoveStarted = false;

	// Investigate Location
	FVector InvestigateLocation = FVector::ZeroVector;

#pragma endregion

#pragma region Alert 

protected:
	// Alert Duration Range
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D AlertDurationRange = FVector2D(1.0f, 3.0f);

	float AlertDurationElapsed = 0.0f;
	float AlertRandomDuration = 0.0f;

	// UnAlert Distance	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float UnAlertDistance = 2000.0f;

public:
	// Set Alert Duration Range
	void SetAlertDurationRange(const FVector2D& InAlertDurationRange)
	{
		AlertDurationRange = InAlertDurationRange;
	}

	// Set Alert Duration Range
	void SetAlertDurationRange(float MinValue, float MaxValue)
	{
		AlertDurationRange = FVector2D(MinValue, MaxValue);
	}

	// Get Alert Duration Range
	FVector2D GetAlertDurationRange() const
	{
		return AlertDurationRange;
	}

	void IncreaseAlertDurationElapsed(float DeltaTime)
	{
		AlertDurationElapsed += DeltaTime;
	}

	float GetAlertDurationElapsed() const
	{
		return AlertDurationElapsed;
	}

	void ResetAlertDuration()
	{
		AlertDurationElapsed = 0.0f;
		AlertRandomDuration = 0.0f;
	}

	void InitializeAlertRandomDuration()
	{
		AlertRandomDuration = FMath::FRandRange(AlertDurationRange.X, AlertDurationRange.Y);
	}

	float GetRandomAlertDuration() const
	{
		return AlertRandomDuration;
	}

	float GetUnAlertDistance() const
	{
		return UnAlertDistance;
	}


#pragma endregion

#pragma region Attack

protected:
	float AttackCooldown = 0.0f;

public:
	void SetAttackCooldown(float InAttackCooldown)
	{
		AttackCooldown = InAttackCooldown;
	}

	float GetAttackCooldown() const
	{
		return AttackCooldown;
	}
#pragma endregion

};

#pragma region ForwardDeclaration

class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UAISenseConfig_Hearing;

#pragma endregion

UCLASS(BlueprintType)
class NERBY_API AAICharacterModule : public ACharacterModule
{
	GENERATED_BODY()

#pragma region Constructor

public:
	// Sets default values for this character's properties
	AAICharacterModule();

#pragma endregion

#pragma region Beginplay

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

#pragma endregion

#pragma region Tick

protected:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

#pragma endregion

#pragma region FAICharacterData

protected:
	// AI Character Data
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Data")
	FAICharacterData AIData;

public:
	// Get AI Character Data
	UFUNCTION(BlueprintCallable, Category = "AI|Data")
	FAICharacterData GetAICharacterData() const 
	{
		return AIData; 
	}

#pragma endregion

#pragma region Sight 

protected:
	// Handle Target Perception Updated
	UFUNCTION()	
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	// Handle Sight Stimulus
	UFUNCTION()	
	void HandleSightStimulus(APawn* TargetPawn, const FAIStimulus& Stimulus);

protected:
	// Check if Target is in Sight
	bool IsTargetInSight(const APawn* TargetPawn) const;

#pragma endregion

#pragma region AIPerception

protected:
	// AI Perception Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Perception")
	UAIPerceptionComponent* AIPerception;

	// Sight Config
	UPROPERTY()	
	UAISenseConfig_Sight* SightConfig;

	// Hearing Config
	UPROPERTY()	
	UAISenseConfig_Hearing* HearingConfig;

#pragma endregion

#pragma region Update
private:
	void EnableUpdateState(EAIState State);
	void DisableUpdateState();

private:
	// Idle 
	bool bUpdateIdle = true;
	void EnableIdleUpdate() { bUpdateIdle = true; }
	void DisableIdleUpdate() { bUpdateIdle = false; }
	bool IsIdleUpdateEnabled() const { return bUpdateIdle; }

	// Patrol 
	bool bUpdatePatrol = false;
	void EnablePatrolUpdate() { bUpdatePatrol = true; }
	void DisablePatrolUpdate() { bUpdatePatrol = false; }
	bool IsPatrolUpdateEnabled() const { return bUpdatePatrol; }

	// Suspicion
	bool bUpdateSuspicion = false;
	void EnableSuspicionUpdate() { bUpdateSuspicion = true; }
	void DisableSuspicionUpdate() { bUpdateSuspicion = false; }
	bool IsSuspicionUpdateEnabled() const { return bUpdateSuspicion; }

	// Alert
	bool bUpdateAlert = false;
	void EnableAlertUpdate() { bUpdateAlert = true; }
	void DisableAlertUpdate() { bUpdateAlert = false; }
	bool IsAlertUpdateEnabled() const { return bUpdateAlert; }

	// Chase
	bool bUpdateChase = false;
	void EnableChaseUpdate() { bUpdateChase = true; }
	void DisableChaseUpdate() { bUpdateChase = false; }
	bool IsChaseUpdateEnabled() const { return bUpdateChase; }

	// Attack
	bool bUpdateAttack = false;
	void EnableAttackUpdate() { bUpdateAttack = true; }
	void DisableAttackUpdate() { bUpdateAttack = false; }
	bool IsAttackUpdateEnabled() const { return bUpdateAttack; }

	// Investigate
	bool bUpdateInvestigate = false;
	void EnableInvestigateUpdate() { bUpdateInvestigate = true; }
	void DisableInvestigateUpdate() { bUpdateInvestigate = false; }
	bool IsInvestigateUpdateEnabled() const { return bUpdateInvestigate; }

	// Dodge
	bool bUpdateDodge = false;
	void EnableDodgeUpdate() { bUpdateDodge = true; }
	void DisableDodgeUpdate() { bUpdateDodge = false; }
	bool IsDodgeUpdateEnabled() const { return bUpdateDodge; }

	// Mock
	bool bUpdateMock = false;
	void EnableMockUpdate() { bUpdateMock = true; }
	void DisableMockUpdate() { bUpdateMock = false; }
	bool IsMockUpdateEnabled() const { return bUpdateMock; }

	// Death
	bool bUpdateDeath = false;
	void EnableDeathUpdate() { bUpdateDeath = true; }
	void DisableDeathUpdate() { bUpdateDeath = false; }
	bool IsDeathUpdateEnabled() const { return bUpdateDeath; }

protected:
	// Update AI State
	void UpdateAIState();

#pragma endregion

#pragma region Hearing

protected:
	// Report noise at a specific location
	void ReportNoise(const FVector& NoiseLocation);

#pragma endregion

#pragma region State

private:
	// Bind On AI State Changed
	UFUNCTION()
	void BindOnAIStateChanged(EAIState NewState);

public:
	// Event when AI State changes
	UPROPERTY(BlueprintAssignable, Category = "AI|State")
	FOnAIStateChangedSignature OnAIStateChanged;

	// Sets default values for this character's properties
	void SwitchAIState(EAIState NewAIState);

#pragma endregion

#pragma region Idle

private:
	void EnterIdleState();
	void UpdateIdleState();
	void ExitIdleState();

#pragma endregion

#pragma region Patrol

private:
	// Patrol
	void EnterPatrolState();
	void UpdatePatrolState();
	void ExitPatrolState();

#pragma endregion

#pragma region Suspicion

private:
	// Suspicion
	void EnterSuspicionState();
	void UpdateSuspicionState();
	void ExitSuspicionState();

#pragma endregion

#pragma region Alert 

private:
	// Alert
	void EnterAlertState();
	void UpdateAlertState();
	void ExitAlertState();

#pragma endregion

#pragma region Chase

private:
	// Chase
	void EnterChaseState();
	void UpdateChaseState();
	void ExitChaseState();

#pragma endregion

#pragma region Attack 

private:
	// Attack
	void EnterAttackState();
	void UpdateAttackState();
	void ExitAttackState();

#pragma endregion

#pragma region Investigate 

private:
	// Search
	void EnterInvestigateState();
	void UpdateInvestigateState();
	void ExitInvestigateState();

#pragma endregion

#pragma region Dodge

private:
	// Dodge
	void EnterDodgeState();
	void UpdateDodgeState();
	void ExitDodgeState();

#pragma endregion

#pragma region Mock 

private:
	// Mock
	void EnterMockState();
	void UpdateMockState();
	void ExitMockState();

#pragma endregion

#pragma region Death

private:
	// Dead
	void EnterDeathState();
	void UpdateDeathState();
	void ExitDeathState();

#pragma endregion

#pragma region Headsup

protected:
	// Headsup Widget Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|UI")
	TObjectPtr<UWidgetComponent> HeadsupWidgetComponent;

	// Headsup Widget Class
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|UI")
	TSubclassOf<UHeadsUpUserWidget> HeadsupWidgetClass;

	// Headsup Widget Instance
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Character|UI")
	TObjectPtr<UHeadsUpUserWidget> HeadsupWidget;

protected:
	// Create Headsup Widget Component
	void CreateHeadsupWidgetComponent();

	// Initialize Headsup Widget
	void InitializeHeadsupWidget();

public:
	// Set Headsup Widget Visibility
	void SetVisiblityHeadsupWidget(bool bIsVisible);

	// Destroy Headsup Widget
	void DestroyHeadsupWidget();

	// Getter for Headsup Widget
	UFUNCTION(BlueprintCallable, Category = "Character|UI")
	UHeadsUpUserWidget* GetHeadsupWidget() const;

	// Update HUD Health
	UFUNCTION(BlueprintCallable, Category = "Character|UI")
	void UpdateHUDHealth(float MinHealth, float MaxHealth, float CurrentHealth);

	// Update HUD Shield
	UFUNCTION(BlueprintCallable, Category = "Character|UI")
	void UpdateHUDShield(float MinShield, float MaxShield, float CurrentShield);

	// Update HUD Energy
	UFUNCTION(BlueprintCallable, Category = "Character|UI")
	void UpdateHUDEnergy(float MinEnergy, float MaxEnergy, float CurrentEnergy);

	// Update HUD Name
	UFUNCTION(BlueprintCallable, Category = "Character|UI")
	void UpdateHUDName(const FString& CharacterName);

	// Set Visibility Progress Bar
	UFUNCTION(BlueprintCallable, Category = "Character|UI")
	void SetVisibilityProgressBar(bool bHealth, bool bShield, bool bEnergy);

#pragma endregion

};
