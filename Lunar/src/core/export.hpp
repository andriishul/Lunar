#pragma once
#ifndef LUNAR_EXPORT_H
#define LUNAR_EXPORT_H

// Static build
#ifdef LUNAR_STATIC_DEFINE
#define LUNAR_EXPORT
#define LUNAR_NO_EXPORT
#else
    // DLL export/import
#ifdef LUNAR_EXPORTS
    // Building the Lunar engine DLL
#define LUNAR_EXPORT __declspec(dllexport)
#else
    // Using the Lunar engine DLL
#define LUNAR_EXPORT __declspec(dllimport)
#endif

#define LUNAR_NO_EXPORT
#endif

// Deprecation
#ifndef LUNAR_DEPRECATED
#define LUNAR_DEPRECATED __declspec(deprecated)
#endif

#define LUNAR_DEPRECATED_EXPORT LUNAR_EXPORT LUNAR_DEPRECATED
#define LUNAR_DEPRECATED_NO_EXPORT LUNAR_NO_EXPORT LUNAR_DEPRECATED

// Optional: placeholder for disabling deprecated API
#ifdef LUNAR_NO_DEPRECATED
    // intentionally empty
#endif

#endif // LUNAR_EXPORT_H