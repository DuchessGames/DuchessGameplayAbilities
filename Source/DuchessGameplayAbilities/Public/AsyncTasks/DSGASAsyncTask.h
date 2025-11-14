
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "DSGASAsyncTask.generated.h"

UCLASS(BlueprintType, meta=(ExposedAsyncProxy = AsyncTask))
class DUCHESSGAMEPLAYABILITIES_API UDSGASAsyncTask : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category= "ExtendedGas|AsyncTask")
	virtual void EndTask();
};
