// HealthComponent.h
// ---------------------------------------------------------------------------
// A small, reusable "health" building block for ANY actor (player, ghost, ...).
//
// How to use it in a Blueprint:
//   1. Add Component -> "Health Component".
//   2. Set "Max Health" in the Details panel.
//   3. When the actor gets hurt, call "Apply Damage" on the component.
//   4. React to the "On Health Changed" / "On Death" events
//      (select the component, then click the green "+" next to the event).
//
// The component only keeps track of numbers and tells others when they
// change. It does NOT decide what dying looks like: the owning Blueprint
// does that (animations, fade-out, game over, ...). That keeps it reusable.
// ---------------------------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

// This generated header must always be the LAST include. Unreal's code
// generator (UHT) writes the reflection glue for this class into it.
#include "HealthComponent.generated.h"

// ---------------------------------------------------------------------------
// Event types ("delegates").
// A delegate is a list of functions to call when something happens.
// "DYNAMIC_MULTICAST" means Blueprints can subscribe to it, and many
// listeners are allowed at once.
// ---------------------------------------------------------------------------

// Fired every time health goes up or down.
//   NewHealth = health after the change
//   Delta     = how much it changed (negative = damage, positive = heal)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, NewHealth, float, Delta);

// Fired exactly once, the moment health reaches 0.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);

/**
 * UHealthComponent
 * Stores MaxHealth / CurrentHealth and offers simple functions to change them.
 *
 * UCLASS specifiers:
 *   ClassGroup=(Custom)          -> listed under "Custom" in the Add Component menu
 *   meta=(BlueprintSpawnableComponent) -> can be added to any Blueprint
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent), DisplayName = "Health Component")
class ELECTRICDREAMSSAMPLE_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Constructor: sets default values.
	UHealthComponent();

	// ----- Settings & state -------------------------------------------------

	// The most health this actor can have. Edit it per Blueprint in Details.
	// EditAnywhere      = editable in the Details panel
	// BlueprintReadOnly = Blueprints can read it, but must use the functions to change health
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.0f;

	// Health right now. It is filled to MaxHealth when the game starts.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (ClampMin = "0.0"))
	float CurrentHealth = 100.0f;

	// ----- Events (Blueprint can listen to these) ---------------------------

	// BlueprintAssignable = shows up as an event you can bind in Blueprints.
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChangedSignature OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnDeathSignature OnDeath;

	// ----- Functions (Blueprint can call these) -----------------------------

	// Removes health. Negative or zero amounts are ignored, and nothing
	// happens once the owner is already dead.
	UFUNCTION(BlueprintCallable, Category = "Health")
	void ApplyDamage(float Amount);

	// Adds health, never above MaxHealth. Dead actors can't be healed.
	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float Amount);

	// Health as a 0..1 fraction (perfect for a progress bar).
	// BlueprintPure = no execution pins; it only returns a value.
	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealthPercent() const;

	// True once health has reached 0.
	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsDead() const;

protected:
	// Called when the game starts: fills health up to MaxHealth.
	virtual void BeginPlay() override;

private:
	// Remembers that OnDeath already fired, so it can never fire twice.
	bool bHasDied = false;
};
