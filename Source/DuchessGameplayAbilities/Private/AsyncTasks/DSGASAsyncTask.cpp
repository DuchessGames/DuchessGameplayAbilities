// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncTasks/DSGASAsyncTask.h"

void UDSGASAsyncTask::EndTask()
{
	SetReadyToDestroy();
	MarkAsGarbage();
}
