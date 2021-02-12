#include <map>
#include <queue>
#include <set>
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include <inverter.h>

using namespace std;

class InvertedIndex {
  map<string, set<int> > invertedIndex;
  int doccount = 0;

  public:
    void addfile(string filename);
    string display();
};

void InvertedIndex::addfile(string filename) {
  ifstream fp(filename);

  if (!fp) {
    cout << "File open error\n";
    return;
  } else {
    doccount++;
  }

  string line, word;

  while (getline(fp, line)) {
    stringstream streamstring(line);
    while (streamstring >> word) {
    for (int i = 0, len = word.size(); i < len; i++) { //removes punctuation from word
      if (ispunct(word[i])) {
        word.erase(i--, 1);
        len = word.size();
      }
    }
      bool foundword = false;
      std::map<string, set<int> >::iterator it = invertedIndex.begin();
      while (it != invertedIndex.end()) { //check whether word is already in inverted index
        if ((*it).first.compare(word) == 0) { //word is already in inverted index
          foundword = true;
          set<int> temp = (*it).second; //save set of ints
          invertedIndex.erase(it); //delete this entry
          temp.insert(doccount - 1); //add current document number to previous set of ints
          invertedIndex.insert(pair<string, set<int> >(word, temp)); //insert new element into inverted index
        }
        it++;
      }
      if (foundword == false) { //add new element into inverted index since word doesn't previously exist in inverted index
        set<int> temp2;
        temp2.insert(doccount - 1);
        invertedIndex.insert(pair<string, set<int> >(word, temp2));
      }
    }
  }
  fp.close();
}

 string InvertedIndex::display() {
   string product = "";
   for (auto element = invertedIndex.begin(); element != invertedIndex.end(); element++) {
      product += element->first;
      product += ":";
      for (auto number = (element->second).begin(); number != (element->second).end(); number++) {
        string somestring = std::to_string(*number);
        product += " ";
        product += somestring;
      }
      product += "\n";
    }
    return product;
  }

string build_inverted_index(string filename) {
  InvertedIndex someinvertedIndex;
  ifstream fp2(filename);
  if (fp2.is_open()) {
    string intermediate2;
    while (getline(fp2, intermediate2)) {
      someinvertedIndex.addfile(intermediate2);
    }
  }
  return someinvertedIndex.display();
}