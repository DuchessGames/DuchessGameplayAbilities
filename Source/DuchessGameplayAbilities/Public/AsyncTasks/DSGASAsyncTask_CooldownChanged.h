// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "DSGASAsyncTask.h"
#include "DSGASAsyncTask_CooldownChanged.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnCooldownChanged, FGameplayTag, CooldownTag, float, TimeRemaining, float, Duration);

UCLASS()
class DUCHESSGAMEPLAYABILITIES_API UDSGASAsyncTask_CooldownChanged : public UDSGASAsyncTask
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "ExtendedGas|AsyncTask")
	FOnCooldownChanged OnCooldownBegin;

	UPROPERTY(BlueprintAssignable, Category = "ExtendedGas|AsyncTask")
	FOnCooldownChanged OnCooldownEnd;

	UFUNCTION(BlueprintCallable, Category = "ExtendedGas|AsyncTask", meta = (BlueprintInternalUseOnly = "true"))
	static UDSGASAsyncTask_CooldownChanged* CreateAsyncTaskCooldownChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayTagContainer CooldownTags, bool UseServerCooldown);

	virtual void EndTask() override;

protected:
	UPROPERTY()
	UAbilitySystemComponent* ASC;

	FGameplayTagContainer CooldownTags;

	bool UseServerCooldown;

	virtual void OnActiveGameplayEffectAddedCallback(UAbilitySystemComponent* Target, const FGameplayEffectSpec& SpecApplied, FActiveGameplayEffectHandle ActiveHandle);
	virtual void CooldownTagChanged(const FGameplayTag CooldownTag, int32 NewCount);

	bool GetCooldownRemainingForTag(FGameplayTagContainer CooldownTags, float& TimeRemaining, float& CooldownDuration) const;
};
