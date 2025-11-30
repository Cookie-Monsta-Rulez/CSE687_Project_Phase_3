/////////////////////////////
// David Zapata
// Professor Scott Roueche
// CSE 687 - Object Oriented Design
// Syracuse University
// Phase 3 - MapReduce
// November 19, 2025
// MapExport3.cpp file - MapExport3 base class source-code file to initialize and define member functions.

#include "Map3.h"
#include "FileManagement3.h"
#include "MapTokenize3.h"
#include <string>
#include <iostream>

extern "C"
{
	__declspec(dllexport)
		Map3* __stdcall CreateMap(FileManagement3* fm, const char* interFile, int mapID, int reduceTotal, std::size_t flushBytes)
	{
		std::cout << "[MapDLL3] CreateMap called for mapper " << mapID << " with" << reduceTotal << " reducers\n";
		return new MapTokenize3(fm, std::string(interFile), mapID, reduceTotal, flushBytes);
	}
	__declspec(dllexport)
		void __stdcall DestroyMap(Map3* instance)
	{
		delete instance;
	}

} // end extern C