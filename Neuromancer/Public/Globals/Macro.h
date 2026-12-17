// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DrawDebugHelpers.h"


#define ENABLE_DEBUG 1
#define ENABLE_DEBUG_PRINT_TO_SCREEN_MACROS 1
#define ENABLE_DEBUG_DRAWING_MACROS 1

#if ENABLE_DEBUG && !(UE_BUILD_SHIPPING || UE_BUILD_TEST)

inline float MacroDuration = 2.f;

#pragma region PrintToScreen 
#if ENABLE_DEBUG_PRINT_TO_SCREEN_MACROS

#define SLOG(x) \
do { if (GEngine) GEngine->AddOnScreenDebugMessage(-1, MacroDuration, FColor::Yellow, x); } while(0)

#define SLOG_KEY(Key, Msg) \
do { if (GEngine) GEngine->AddOnScreenDebugMessage(Key, MacroDuration, FColor::Yellow, Msg); } while(0)

#define SLOGF_KEY(Key, Color, Format, ...) \
do { if (GEngine) GEngine->AddOnScreenDebugMessage(Key, MacroDuration, Color, FString::Printf(TEXT(Format), ##__VA_ARGS__)); } while(0)

#else

#define SLOG(x)
#define SLOG_KEY(Key, Msg)
#define SLOGF_KEY(Key, Color, Format, ...)

#endif
#pragma endregion PrintToScreen

#pragma region DebugDraw
#if ENABLE_DEBUG_DRAWING_MACROS

#define POINT(World, x, c) \
do { if (World) DrawDebugPoint(World, x, 10.f, c, false, MacroDuration); } while(0)

#define LINE(World, x1, x2, c) \
do { if (World) DrawDebugLine(World, x1, x2, c, false, MacroDuration); } while(0)

#define ONE_FRAME_LINE(World, x1, x2, c) \
do { if (World) DrawDebugLine(World, x1, x2, c, false, 0.f); } while(0)

#define CAPSULE(World, x, hh, r, c) \
do { if (World) DrawDebugCapsule(World, x, hh, r, FQuat::Identity, c, false, MacroDuration); } while(0)

#else

#define POINT(World, x, c)
#define LINE(World, x1, x2, c)
#define ONE_FRAME_LINE(World, x1, x2, c)
#define CAPSULE(World, x, hh, r, c)

#endif
#pragma endregion DebugDraw

#else

#define SLOG(x)
#define SLOG_KEY(Key, Msg)
#define SLOGF_KEY(Key, Color, Format, ...)
#define POINT(World, x, c)
#define LINE(World, x1, x2, c)
#define ONE_FRAME_LINE(World, x1, x2, c)
#define CAPSULE(World, x, hh, r, c)

#endif
