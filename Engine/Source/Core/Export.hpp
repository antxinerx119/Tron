#pragma once

#ifdef TRON_ENGINE_EXPORTS
#define TRON_API __declspec(dllexport)
#else
#define TRON_API __declspec(dllimport)
#endif
