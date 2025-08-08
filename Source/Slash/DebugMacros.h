#pragma once

#include "DrawDebugHelpers.h"

// Creates a macro that takes a location vector then checks GetWorld() and, if GetWorld() isn't a null pointer, draws red debug spheres at the item location(s).
#define DRAW_SPHERE(Location) if (GetWorld()) DrawDebugSphere(GetWorld(), Location, 25.f, 12, FColor::Red, true);

// Creates a macro that takes a location vector and debug sphere colour then checks GetWorld() and, if GetWorld() isn't a null pointer, draws debug spheres at the item location(s) for 5 seconds.
#define DRAW_SPHERE_COLOUR(Location, Color) if (GetWorld()) DrawDebugSphere(GetWorld(), Location, 8.f, 12, Color, false, 5.f);

// Creates a macro that draws a debug sphere for a single frame.
#define DRAW_SPHERE_SingleFrame(Location) if (GetWorld()) DrawDebugSphere(GetWorld(), Location, 25.f, 12, FColor::Red, false, -1.f);

// Creates a macro that takes start and end location vectors and draws a debug line from the item location, to 100 units in front of the item.
#define DRAW_LINE(StartLocation, EndLocation) if (GetWorld()) DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, true, -1.f, 0, 1.f);

// Creates a macro that draws a debug line for a single frame.
#define DRAW_LINE_SingleFrame(StartLocation, EndLocation) if (GetWorld()) DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, -1.f, 0, 1.f);

// Creates a macro that takes a location vector and draws a debug point 100 units in front of the item (if DRAW_LINE is used, then the point will be at the end of the debug line).
#define DRAW_POINT(Location) if (GetWorld()) DrawDebugPoint(GetWorld(), Location, 15.f, FColor::Red, true);

// Creates a macro that draws a debug point for a single frame.
#define DRAW_POINT_SingleFrame(Location) if (GetWorld()) DrawDebugPoint(GetWorld(), Location, 15.f, FColor::Red, false, -1.f);

// Combines the DRAW_LINE and DRAW_POINT macros.
#define DRAW_VECTOR(StartLocation, EndLocation) if (GetWorld()) \
{\
DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, true, -1.f, 0, 1.f); \
DrawDebugPoint(GetWorld(), EndLocation, 15.f, FColor::Red, true); \
}

// Creates a macro that draws a vector for a single frame.
#define DRAW_VECTOR_SingleFrame(StartLocation, EndLocation) if (GetWorld()) \
{\
DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, -1.f, 0, 1.f); \
DrawDebugPoint(GetWorld(), EndLocation, 15.f, FColor::Red, false, -1.f); \
}

// Creates a macro that takes location and rotation vectors and draws a red debug capsule at that location.
#define DRAW_CAPSULE(Location, Rotation) if(GetWorld()) DrawDebugCapsule(GetWorld(), Location, 30.f, 25.f, Rotation, FColor::Red, true, -1.f, 0, 1.f);

