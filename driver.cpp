#include<iostream>
#include "markovMat.h"
#include "markovList.h"
using namespace std;

int main()
{
	/*prints out the Markov matrix*/
	cout << "Markov matrix: \n";
	markovMat* chain1 = new markovMat("corpus.txt");
	//markovMat* chain1 = new markovMat("corpusTest.txt");
	cout << chain1->generate(100) << endl;

	/*prints out the Markov list*/
	cout << "\n\nMarkov list: \n";
	markovList* chain2 = new markovList("corpus.txt");
	//markovList* chain2 = new markovList("corpusTest.txt");
	cout << chain2->generate(100) << endl;
	
	return 0;
}