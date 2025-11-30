/////////////////////////////
// David Zapata
// Professor Scott Roueche
// CSE 687 - Object Oriented Design
// Syracuse University
// Phase 3 - MapReduce 
// November 19, 2025
// MapTokenize.cpp file - MapTokenzie base class source-code file to initialize and define member functions.

#include "MapTokenize3.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <functional>
#include <sstream>


using std::string;
using std::vector;

MapTokenize3::MapTokenize3(FileManagement3* fm, std::string interFile, int mapID, int reduceTotal, std::size_t flushBytes)
	: fm(fm), interName(std::move(interFile)), mapID(mapID), reduceTotal(reduceTotal), flushBytes(flushBytes), buffer(static_cast<size_t>(reduceTotal))

{
	std::cout << "[MapTokenize3] Constructor: Total Mappers:" << mapID << " Total Reducers:" << reduceTotal << "\n";



}

MapTokenize3::~MapTokenize3()
{
	finalize();
}

// function to tokenize input line into words
void MapTokenize3::map(const string& key, const string& line)
{
	vector<string> tokens;
	tokens.reserve(32);
	tokenize(line, tokens);

	for (const auto& t : tokens)
	{
		if (t.empty())
		{
			continue;
		} // end if

		std::size_t h = std::hash<string>{}(t);
		int reduceNum = static_cast<int>(h % reduceTotal);

		exportData(reduceNum, t, "1");
	} // end for loop

} // end map function

// function that removes punctuation, whitespace, and capitalization
void MapTokenize3::tokenize(const string& line, vector<string>& out)
{
	out.clear();
	string current;
	current.reserve(32);

	auto push = [&]()
		{
			if (!current.empty())
			{
				std::transform(current.begin(), current.end(), current.begin(),
					[](unsigned char c) {return static_cast<char>(std::tolower(c)); });
				out.emplace_back(std::move(current));
				current.clear();
			} // end if
		}; // end push

	for (unsigned char ch : line)
	{
		if (std::isalnum(ch))
		{
			current.push_back(static_cast<char>(ch));
		} // end if
		else
		{
			push();
		} // end else
	} // end for

	push();

} // end tokenize function

// function that exports key and value
void MapTokenize3::exportData(int reduceNum, const string& key, const string& line)
{
	if (key.empty())
		return;

	auto& buff = buffer[static_cast<size_t>(reduceNum)];
	buff.append(key);
	buff.push_back('\t');
	buff.append(line);
	buff.push_back('\n');

	if (buff.size() >= flushBytes)
	{
		flush(reduceNum);
	} // end if

} // end exportData function

// function to clear data from memory for each # of reducers
void MapTokenize3::flush(int reduceNum)
{
	if (!fm)
		return;

	auto& buff = buffer[static_cast<size_t>(reduceNum)];
	if (buff.empty())
		return;

	const std::string fileName = createFile(reduceNum);

	if (!fm->openInter(fileName, reduceNum))
	{
		std::cerr << "[MapTokenize3] openInter failed for " << fileName << "\n";
		return;
	}

	if (!fm->appendInter(reduceNum, buff))
	{
		std::cerr << "[MapTokenize3] appendInter failed for " << fileName << "\n";
	}

	buff.clear();

} // end flush function

// function that takes data in memory gets written
void MapTokenize3::finalize()
{
	if (!fm)
		return;

	for (int r = 0; r < reduceTotal; ++r)
	{
		flush(r);
	}

	fm->closeInter();
} //  end finalize function

// function to create intermediate file name based upon mapper # and reducer #
std::string MapTokenize3::createFile(int reduceNum)
{
	std::ostringstream oss;
	oss << interName << "_m" << mapID << "_r" << reduceNum << ".txt";
	return oss.str();
}