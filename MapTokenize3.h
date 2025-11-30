/////////////////////////////
// David Zapata
// Professor Scott Roueche
// CSE 687 - Object Oriented Design
// Syracuse University
// Phase 3 - MapReduce
// November 19, 2025
// MapTokenize3.h file - Header file to define the MapTokenize class definitions
// //////////////////////////

#pragma once
#include "Map3.h"
#include "FileManagement3.h"
#include <string>
#include <vector>

class MapTokenize3 : public Map3
{

public:
	MapTokenize3(FileManagement3* fm, std::string interFile, int mapID, int reduceTotal, std::size_t flushBytes);
	~MapTokenize3() override;

	void map(const std::string& key, const std::string& line) override;
	void finalize() override;

private:
	static void tokenize(const std::string& line, std::vector<std::string>& out);
	void exportData(int reduceNum, const std::string& key, const std::string& line);
	void flush(int reduceNum);
	std::string createFile(int reduceNum);

private:
	FileManagement3* fm;
	std::string interName;
	std::size_t flushBytes;
	int mapID;
	int reduceTotal;
	std::vector<std::string> buffer;

}; // end class MapTokenize3
