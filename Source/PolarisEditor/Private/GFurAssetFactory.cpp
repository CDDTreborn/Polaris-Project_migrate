// Fill out your copyright notice in the Description page of Project Settings.


#include "GFurAssetFactory.h"
#include "GFurAsset.h"

UGFurAssetFactory::UGFurAssetFactory()
{
	SupportedClass = UGFurAsset::StaticClass();
	bCreateNew = true;
}

UObject* UGFurAssetFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName,
	EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	return NewObject<UGFurAsset>(InParent, InClass, InName, Flags, Context);
}