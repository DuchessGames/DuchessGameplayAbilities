
#pragma once

#include "CoreMinimal.h"
#include "DSGASAsyncTask.h"
#include "AbilitySystemComponent.h"
#include "DSGASAsyncTask_AttributeChanged.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, FGameplayAttribute, Attribute, float, NewValue, float, OldValue);

UCLASS()
class DUCHESSGAMEPLAYABILITIES_API UDSGASAsyncTask_AttributeChanged : public UDSGASAsyncTask
{
	GENERATED_BODY()
	public:
	UPROPERTY(BlueprintAssignable, Category = "ExtendedGas|AsyncTask")
	FOnAttributeChanged OnAttributeChanged;
	
	UFUNCTION(BlueprintCallable, Category = "ExtendedGas|AsyncTask", meta = (BlueprintInternalUseOnly = "true"))
	static UDSGASAsyncTask_AttributeChanged* CreateAsyncTaskAttributeChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute);

	UFUNCTION(BlueprintCallable, Category= "ExtendedGas|AsyncTask", meta = (BlueprintInternalUseOnly = "true"))
	static UDSGASAsyncTask_AttributeChanged* CreateAsyncTaskAttributesChange(UAbilitySystemComponent* AbilitySystemComponent, TArray<FGameplayAttribute> Attributes);
	
	virtual void EndTask() override;

protected:
	UPROPERTY()
	UAbilitySystemComponent* ASC;

	FGameplayAttribute AttributeToListenFor;
	TArray<FGameplayAttribute> AttributesToListenFor;

	void AttributeChanged(const FOnAttributeChangeData& Data) const;
};
