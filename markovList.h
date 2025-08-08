/*In the markovList function, the only code added by me is indicated with a --- in a comment above it. In the generate function, the first 2 lines were given by the professor.*/
#ifndef MARKOVLIST_H
#define MARKOVLIST_H

#include<map>
#include<fstream>
#include<sstream>
#include<iostream>
#include<stdlib.h>
using namespace std;

class markovList
{
	private:
		/*edge struct: stores data for each edge*/
		struct edge
		{
			edge* next;
			float num;
			string value;
		};
		//size of the corpus
		int corpusSize;
		map<string, edge*> corpus;
	public:
		markovList(const char*);
		~markovList();
		
		string generate(int);
};

markovList::markovList(const char* filename)
{
	ifstream file(filename);
	stringstream parser, splitter;
	string line, index, word;
	float weight;
	edge* newEdge;
	int i = 0;
	srand (time(0));
	
	if(file.good()) 
	{
		file >> corpusSize;
		file.ignore(1, '\n');
		
		while(getline(file, line, '\n')) //map every word to a position in the matrix, keep the line in an array of buffers for later
		{
			parser.clear();
			parser << line;
			getline(parser, index,',');	//pulls the first word of the line, which is the node for which we're making a list of neighbors
			//initialize an empty list at the index---
			corpus[index] = NULL;

			while(getline(parser, word, ','))
			{
				//allocate a new node in the edge list---
				newEdge = new edge;
				newEdge->next = corpus[index];
				splitter.clear();
				splitter.str(word);
				splitter >> word >> weight;
				//stick word and weight on the node you've just allocated---
				newEdge->num = weight;
				newEdge->value = word;
				//make sure your new node is attached to the list---
				corpus[index] = newEdge;
			}
		}
	}
}

markovList::~markovList()
{
//write this
	//for going through the list
	edge* prev;
	edge* current;

	//for going through the map
	map<string, edge*>::iterator it;
	for(it = corpus.begin(); it != corpus.begin(); it++)
	{
		//set prev to NULL so stuff doesn't break
		prev = NULL;
		//set current to the first edge in the map
		current = it->second;
		//loop through the list and delete all the edges
		while(current)
		{
			prev = current;
			current = current->next;
			delete prev;
		}
	}
}
		 
string markovList::generate(int length)
{
	map<string, edge*>::iterator it = corpus.begin();	//initialize an iterator to find a random node in the next line
	advance(it,rand() % corpusSize);	//this grabs a random node from your corpus as a starting point
//write the rest of this
	//set node to the first edge in the map and word to the first word in the map
	edge* node = it->second;
	string word = it->first;
	float roll;
	float check;

	//outer for loop repeats length times
	for(int i = 0; i < length; i++)
	{
		//get a random float and set check to zero
		roll = (float)rand()/RAND_MAX;
		check = 0;
		//while there's still an edge, keep traversing
		while(node)
		{
			//increase check
			check += node->num;
			//enough weight has been accumulated
			if(roll < check)
			{
				//add the string in node->value to the word
				word = word + " " + node->value;
				node = corpus[node->value];
				break;
			}
			node = node->next;
		}		 
	}

	//return the words
	return word;
}


#endif