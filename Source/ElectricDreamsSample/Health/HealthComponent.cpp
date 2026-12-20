// HealthComponent.cpp
// The actual code behind the functions declared in HealthComponent.h.

#include "HealthComponent.h"

UHealthComponent::UHealthComponent()
{
	// This component never needs to run code every frame, so ticking is off.
	// (Saves a little performance for every ghost in the level.)
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay(); // always let the parent class do its own setup first

	// Every actor starts the game with full health.
	CurrentHealth = MaxHealth;
	bHasDied = false;
}

void UHealthComponent::ApplyDamage(float Amount)
{
	// Ignore "zero" or negative damage, and ignore hits after death.
	if (Amount <= 0.0f || IsDead())
	{
		return;
	}

	const float OldHealth = CurrentHealth;

	// Subtract the damage, but never go below 0 or above MaxHealth.
	CurrentHealth = FMath::Clamp(CurrentHealth - Amount, 0.0f, MaxHealth);

	// Tell every listener (HUD, owner Blueprint, ...) what changed.
	// Delta is negative here because health went down.
	OnHealthChanged.Broadcast(CurrentHealth, CurrentHealth - OldHealth);

	// Did that hit kill us? Fire OnDeath exactly once.
	if (CurrentHealth <= 0.0f && !bHasDied)
	{
		bHasDied = true;
		OnDeath.Broadcast();
	}
}

void UHealthComponent::Heal(float Amount)
{
	// Healing nothing, or healing the dead, does nothing.
	if (Amount <= 0.0f || IsDead())
	{
		return;
	}

	const float OldHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);

	// Only broadcast if something actually changed (e.g. not already full).
	if (!FMath::IsNearlyEqual(CurrentHealth, OldHealth))
	{
		OnHealthChanged.Broadcast(CurrentHealth, CurrentHealth - OldHealth);
	}
}

float UHealthComponent::GetHealthPercent() const
{
	// Guard against dividing by zero if someone sets MaxHealth to 0.
	return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
}

bool UHealthComponent::IsDead() const
{
	return bHasDied || CurrentHealth <= 0.0f;
}
