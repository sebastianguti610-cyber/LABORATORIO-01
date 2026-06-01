// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesUSFX_012026GameMode.generated.h"

// Declaración adelantada para evitar includes pesados en el .h
class AEnemigo;

UCLASS(MinimalAPI)
class ANavesUSFX_012026GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesUSFX_012026GameMode();

	// -------------------------------------------------------
	// Parámetros del spawn de enemigos (editables en el Editor)
	// -------------------------------------------------------

	/** Número de enemigos que se generan al iniciar la partida */
	UPROPERTY(Category = "Enemigos", EditAnywhere, BlueprintReadWrite)
	int32 NumEnemigos = 5;

	/** Rango en X dentro del cual se distribuyen los enemigos al nacer */
	UPROPERTY(Category = "Enemigos", EditAnywhere, BlueprintReadWrite)
	float RangoSpawnX = 1500.f;

	/** Rango en Y dentro del cual se distribuyen los enemigos al nacer */
	UPROPERTY(Category = "Enemigos", EditAnywhere, BlueprintReadWrite)
	float RangoSpawnY = 1500.f;

	/** Altura Z a la que se spawnean los enemigos */
	UPROPERTY(Category = "Enemigos", EditAnywhere, BlueprintReadWrite)
	float AlturaSpawn = 0.f;

protected:
	virtual void BeginPlay() override;

private:
	/** Spawnea todos los enemigos en posiciones aleatorias */
	void SpawnearEnemigos();

	/** Referencia a los enemigos instanciados (por si los necesitas después) */
	TArray<AEnemigo*> ListaEnemigos;
};