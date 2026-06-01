// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX_012026GameMode.h"
#include "NavesUSFX_012026Pawn.h"
#include "Enemigo.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"

// ============================================================
//  Constructor
// ============================================================

ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
	DefaultPawnClass = ANavesUSFX_012026Pawn::StaticClass();
}

// ============================================================
//  BeginPlay  –  punto de entrada al inicio de la partida
// ============================================================

void ANavesUSFX_012026GameMode::BeginPlay()
{
	Super::BeginPlay();

	SpawnearEnemigos();
}

// ============================================================
//  SpawnearEnemigos
// ============================================================

void ANavesUSFX_012026GameMode::SpawnearEnemigos()
{
	UWorld* Mundo = GetWorld();
	if (!Mundo)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameMode: GetWorld() retornó null. No se spawnean enemigos."));
		return;
	}

	ListaEnemigos.Empty();

	// Parámetros de spawn: sin colisión que impida la creación
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	for (int32 i = 0; i < NumEnemigos; ++i)
	{
		// ── Posición aleatoria dentro del rango configurado ──
		const float X = FMath::RandRange(-RangoSpawnX, RangoSpawnX);
		const float Y = FMath::RandRange(-RangoSpawnY, RangoSpawnY);
		const FVector PosicionSpawn(X, Y, AlturaSpawn);

		// Rotación neutra al nacer
		const FRotator RotacionSpawn = FRotator::ZeroRotator;

		// ── Spawnear el actor ──
		AEnemigo* NuevoEnemigo = Mundo->SpawnActor<AEnemigo>(
			AEnemigo::StaticClass(),
			PosicionSpawn,
			RotacionSpawn,
			SpawnParams);

		if (NuevoEnemigo)
		{
			// Personalizar waypoints para que cada enemigo explore
			// una zona del escenario proporcional a su posición de spawn
			NuevoEnemigo->LimiteMin = FVector(-2000.f, -2000.f, 0.f);
			NuevoEnemigo->LimiteMax = FVector(2000.f, 2000.f, 0.f);
			NuevoEnemigo->NumWaypoints = 8;

			// Variar velocidad para que no se muevan de forma idéntica
			NuevoEnemigo->VelocidadMovimiento = FMath::RandRange(400.f, 800.f);

			ListaEnemigos.Add(NuevoEnemigo);

			UE_LOG(LogTemp, Log,
				TEXT("GameMode: Enemigo %d spawneado en (%.0f, %.0f, %.0f) | vel=%.0f"),
				i + 1, X, Y, AlturaSpawn, NuevoEnemigo->VelocidadMovimiento);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("GameMode: Falló el spawn del enemigo %d."), i + 1);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("GameMode: %d / %d enemigos creados correctamente."),
		ListaEnemigos.Num(), NumEnemigos);
}