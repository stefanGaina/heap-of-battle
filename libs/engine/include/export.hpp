#pragma once

#ifdef _WIN32
#ifdef HOB_EXPORTS
#define HOB_API __declspec(dllexport)
#else
#define HOB_API
#endif
#else
#define HOB_API
#endif
