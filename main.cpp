#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <random>
#include "corpus.h"

using namespace std;

const int N = 3;
const int WordSize = 20;



void initial_syntax(int n_val, int word_limit) {
    string model_name = "";

    switch (n_val) {
        case 1:
            model_name = "UNIGRAM MODEL (N=1)";
            break;
        case 2:
            model_name = "BIGRAM MODEL (N=2)";
            break;
        case 3:
            model_name = "TRIGRAM MODEL (N=3)";
            break;
        default:
            model_name = "CUSTOM N-GRAM MODEL";
            break;
    }

    cout << "========================================" << endl;
    cout << "              SIDDH-GRAM                " << endl;
    cout << "  Basic Text Prediction Model (N-Gram)  " << endl;
    cout << "========================================" << endl;
    cout << " Active Mode   : " << model_name << endl;
    cout << " Output Limit  : " << word_limit << " words" << endl;
    cout << " Status        : Ready" << endl;
    cout << "========================================" << endl << endl;
}


vector<string> tokenize(const string& text) {
    // TODO: Handle punctuations && read from .txt file
    stringstream ss(text);
    string word;
    vector<string> words;
    while (ss >> word) {
        words.push_back(word);
    }

    return words;
}



void generate_text(string context, 
                             int words_generated, 
                             unordered_map<string, unordered_map<string, int>>& model, 
                             mt19937& gen) {

    //basecase - 1
    if (words_generated >= WordSize) {
        return;
    }
    //basecase - 2
    if (model.find(context) == model.end() || model[context].empty()) {
        cout << " [End of prediction]";
        return;
    }
    int total_frequency = 0;
    for (auto pair : model[context]) {
        total_frequency += pair.second; 
    }
    uniform_int_distribution<int> dist(1, total_frequency);
    int random_pick = dist(gen);

    string chosen_word = "";
    int randomly_choosen = 0;

    for (auto pair : model[context]) {
        randomly_choosen += pair.second;
        
        if (random_pick <= randomly_choosen) {
            chosen_word = pair.first;
            break;
        }
    }
    cout << " " << chosen_word;
    vector<string> context_words = tokenize(context); // seperating it by one string one word
    context_words.erase(context_words.begin()); // sliding the window
    context_words.push_back(chosen_word);
    string new_context = "";
    size_t i = 0;
    while (i < context_words.size()) {
        new_context += context_words[i]; // again converting the new context string vector to a string to pass to the next recursive call
        if (i < context_words.size() - 1) {
            new_context += " "; // to add space in between
        }
        i++;
    }


    generate_text(new_context, words_generated + 1, model, gen);
}

int main() {

    string corpus = readFile("corpus.txt");
    vector<string> words = tokenize(corpus);
    unordered_map<string, unordered_map<string, int>> model;
    vector<string> window;
    size_t index = 0;

    while (index < words.size()) {
        window.push_back(words[index]);
        index++;

        if (window.size() == N) {
            
            string context_key = "";
            size_t j = 0;
            while (j < N - 1) {
                context_key += window[j];
                if (j < N - 2) {  
                    context_key += " "; // adding space between the words
                }
                j++;
            }
            string next_word = window[N - 1];
            model[context_key][next_word]++;
            window.erase(window.begin());
        }
    }

    initial_syntax(N, WordSize);
    string input;

    while(true){
        
        cout << "Enter a word or phrase : ";
        cin >> ws; 
        getline(cin, input);

        if(input == "exit"){
            break;
        }
        vector<string> input_words = tokenize(input);


        if (input_words.size() < N - 1) {
            cout << "Please enter at least " << N - 1 << " word(s).\n";
            continue;;
        }
        
        string input_context = "";
        size_t start_idx = input_words.size() - (N - 1);
        size_t i = start_idx;

        while (i < input_words.size()) {
            input_context += input_words[i];
            if (i < input_words.size() - 1) {
                input_context += " ";
            }
            i++;
        }

        cout << "\nGenerated text: " << input;
        random_device rd;
        mt19937 gen(rd()); 
        string predicted_text[WordSize];
        int words_generated = 0;

        generate_text(input_context, words_generated, model, gen);
        cout << "\n";
    }

    return 0;

}