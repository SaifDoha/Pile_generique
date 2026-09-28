#ifndef PILE_EXPORT_H
#define PILE_EXPORT_H

#ifdef BUILD_DLL
    #define PILE_API __declspec(dllexport)
#else
    #define PILE_API __declspec(dllimport)
#endif

#endif // PILE_EXPORT_H
