// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncTasks/DSGASAsyncTask_AttributeChanged.h"

UDSGASAsyncTask_AttributeChanged* UDSGASAsyncTask_AttributeChanged::CreateAsyncTaskAttributeChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute)
{
	UDSGASAsyncTask_AttributeChanged* Task = NewObject<UDSGASAsyncTask_AttributeChanged>();
	Task->ASC = AbilitySystemComponent;
	Task->AttributeToListenFor = Attribute;

	if (!IsValid(AbilitySystemComponent) || !Attribute.IsValid())
	{
		Task->RemoveFromRoot();
		return nullptr;
	}

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(Task, &ThisClass::AttributeChanged);

	return Task;
}

UDSGASAsyncTask_AttributeChanged* UDSGASAsyncTask_AttributeChanged::CreateAsyncTaskAttributesChange(UAbilitySystemComponent* AbilitySystemComponent, TArray<FGameplayAttribute> Attributes)
{
	UDSGASAsyncTask_AttributeChanged* Task = NewObject<UDSGASAsyncTask_AttributeChanged>();
	Task->ASC = AbilitySystemComponent;
	Task->AttributesToListenFor = Attributes;

	if (!IsValid(AbilitySystemComponent) || Attributes.Num() < 1)
	{
		Task->RemoveFromRoot();
		return nullptr;
	}

	for (FGameplayAttribute Attribute : Attributes)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(Task, &ThisClass::AttributeChanged);
	}

	return Task;
}

void UDSGASAsyncTask_AttributeChanged::EndTask()
{
	if (IsValid(ASC))
	{
		ASC->GetGameplayAttributeValueChangeDelegate(AttributeToListenFor).RemoveAll(this);

		for (FGameplayAttribute Attribute : AttributesToListenFor)
		{
			ASC->GetGameplayAttributeValueChangeDelegate(Attribute).RemoveAll(this);
		}
	}
	Super::EndTask();
}

void UDSGASAsyncTask_AttributeChanged::AttributeChanged(const FOnAttributeChangeData& Data) const
{
	OnAttributeChanged.Broadcast(Data.Attribute, Data.NewValue, Data.OldValue);
}
