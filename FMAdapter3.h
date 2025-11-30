/////////////////////////////
// David Zapata
// Professor Scott Roueche
// CSE 687 - Object Oriented Design
// Syracuse University
// Phase 2 - MapReduce
// November 19, 2025
// FMAdapter3.h file - File that connects FileManagement3 DLL interface 
// with FileManagement implementation

#pragma once
#include "FileManagement3.h"
#include "FileManagement.h"
#include <fstream>
#include <vector>
#include <iostream>

class FMAdapter3 : public FileManagement3
{
public:
	explicit FMAdapter3(FileManagement& fm, int reduceTotal) 
		: fm(fm), reduceTotal(reduceTotal) 
	{
	
		interFiles.resize(reduceTotal);
	
	}

	// open file for specific reducer
	bool openInter(const std::string& file, int reduceNum) override
	{
		if (reduceNum < 0 || reduceNum >= reduceTotal)
		{
			std::cerr << "[FMAdapter3] invalid reducer number: " << reduceNum << "\n";
			return false;
		} // end if

		if (interFiles[reduceNum].is_open())
		{
			return true;
		} // end if

		std::filesystem::path p(file);
		interFiles[reduceNum] = fm.openTemp(p.filename().string());
		
		if (!interFiles[reduceNum].is_open())
		{
			std::cerr << "[FMAdapter3] did not open: " << file << "\n";
			return false;
		} // end if

		std::cout << "[FMAdapter3] Opened file: " << file << " for reducer " << reduceNum << "\n";
		return true;
	} // end openInter

	// add data to appropriate reducer file
	bool appendInter(int reduceNum, const char* data, std::size_t len) override
	{
		if (reduceNum < 0 || reduceNum >= reduceTotal)
		{
			std::cerr << "[FMAdapter3] invalid reducer number: " << reduceNum << "\n";
			return false;
		} // end if

		if (!interFiles[reduceNum].is_open())
		{
			std::cerr << "[FMAdapter3] file not open for reducer number: " << reduceNum << "\n";
			return false;
		} // end if

		interFiles[reduceNum].write(data, static_cast<std::streamsize>(len));
		return static_cast<bool>(interFiles[reduceNum]);
		
	} // end appendInter

	// close all files
	void closeInter() override
	{
		for (int r = 0; r < reduceTotal; r++)
		{
			if (interFiles[r].is_open())
			{
				interFiles[r].flush();
				interFiles[r].close();
				std::cout << "[FMAdapter3] File closed for reducer #: " << r << "\n";
			} // end if
		} // end for
	} // end closeInter

private:
	FileManagement& fm;
	int reduceTotal;
	std::vector<std::ofstream> interFiles;

}; // end FMAdapter class
