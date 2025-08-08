/*In the markovMat function, the only code added by me is indicated with a --- in a comment above it. In the generate function, the first 2 lines are given.*/
#ifndef MARKOVMAT_H
#define MARKOVMAT_H

#include<map>
#include<fstream>
#include<sstream>
#include<iostream>
#include<stdlib.h>
using namespace std;

class markovMat
{
	private:
		struct matrix{
			map<string, int> buckets;
			float** arr;
		};
		matrix corpus;
		int corpusSize;
	public:
		markovMat(const char*);
		~markovMat();
		
		string generate(int);
};

markovMat::markovMat(const char* filename)
{
	ifstream file(filename);
	stringstream* parser;
	stringstream splitter;
	string line, word;
	float weight;
	int i = 0;
	srand (time(0));
	
	if(file.good()) 
	{
		file >> corpusSize;
		file.ignore(1, '\n');
		//allocate memory for the matrix and set every value to 0---
		corpus.arr = new float*[corpusSize];
		for(int i = 0; i < corpusSize; i++)
		{
			corpus.arr[i] = new float[corpusSize]; 
			for(int j = 0; j < corpusSize; j++)
			{
				corpus.arr[i][j] = 0;
			}
		}
		
		parser = new stringstream[corpusSize];
		
		while(getline(file, line, '\n')) //map every word to a position in the matrix, keep the line in an array of buffers for later
		{
			parser[i] << line;
			getline(parser[i], word,',');
			//assign an index number to the map for the current word---
			corpus.buckets[word] = i;
			i++;
		}

		for(i = 0; i < corpusSize; i++) //populate matrix using buffer array
		{
			while(getline(parser[i], word, ','))
			{
				splitter.clear();
				splitter.str(word);
				splitter >> word >> weight;
				//add weight into the matrix, with the first index as the starting node and the second index at the destination node---
				corpus.arr[i][i] = weight;
			}
		}
	}
}

markovMat::~markovMat()
{
//write this
	for(int i = 0; i < corpusSize; i++)
	{
		delete corpus.arr[i];
	}
	delete corpus.arr;
}

string markovMat::generate(int length)
{
	//pick random starting node
	map<string, int>::iterator it = corpus.buckets.begin();		//initialize an iterator to find a random node in the next line
	advance(it,rand() % corpusSize);	//this grabs a random node from your corpus as a starting point
//write this
	string word = it->first;
	int current = it->second;
	float roll;
	float check;
	for(int j = 0; j < length; j++)
	{
		roll = (float)rand()/RAND_MAX;
		check = 0;
		for(int  i = 0; i < corpusSize; i++)
		{
			//it->second = corpus.buckets[word];
			check += corpus.arr[current][it->second];
			if(roll < check)
			{
				word = word + " " + it->first;
				//current = corpus.buckets[word];
				break;
			}
		}
	}

	return word;
}

#endif