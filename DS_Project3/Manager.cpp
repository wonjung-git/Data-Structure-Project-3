#include "Manager.h"
#include <sstream>

using namespace std;

Manager::Manager() : graph(nullptr)
{

}

Manager::~Manager()
{
    delete graph;
}

void Manager::printSuccess(const string& command, const string& body)
{
    fout << "=========" << command << "=========" << endl;
    fout << body << endl;
    fout << "======================" << endl << endl;
}

void Manager::printErrorCode(int code)
{
    fout << "=========ERROR=========" << endl;
    fout << code << endl;
    fout << "======================" << endl << endl;
}

bool Manager::run(const char* commandFile, const char* logFile)
{
    fin.open(commandFile);
    fout.open(logFile, ios::app);

    //file open and command check
    if (fin.is_open()) {
        string line;
        while (getline(fin, line)) {
            try {
                if (!line.empty() && line.back() == '\r') line.pop_back();

                vector<string> args = split(line, ' ');
                if (args.empty()) continue;
                string command = args[0];
                args.erase(args.begin());

                if (command == "LOAD") {
                    if (args.size() != 1) throw 100;
                    LOAD(args[0].c_str());
                }
                else if (command == "PRINT") {
                    if (args.size() != 0) throw 200;
                    PRINT();
                }
                else if (command == "BFS") {
                    if (args.size() != 2) throw 300;
                    if (!int_right(args[1])) throw 300;  // not int -> error
                    if (args[0].size() != 1) throw 300;  // option must one char

                    mBFS(args[0].c_str()[0], stoi(args[1]));
                }
                else if (command == "DFS") {
                    if (args.size() != 2) throw 400;
                    if (!int_right(args[1])) throw 400;  // not int -> error
                    if (args[0].size() != 1) throw 400;  // option must one char

                    mDFS(args[0].c_str()[0], stoi(args[1]));
                }
                else if (command == "KRUSKAL") {
                    if (args.size() != 0) throw 500;
                    mKRUSKAL();
                }
                else if (command == "DIJKSTRA") {
                    if (args.size() != 2) throw 600;
                    if (!int_right(args[1])) throw 600;  // not int -> error
                    if (args[0].size() != 1) throw 600;  // option must one char

                    mDIJKSTRA(args[0].c_str()[0], stoi(args[1]));
                }
                else if (command == "BELLMANFORD") {
                    if (args.size() != 3) throw 700;
                    if (!int_right(args[1]) || !int_right(args[2])) throw 700;  // not int -> error
                    if (args[0].size() != 1) throw 700;  // option must one char

                    mBELLMANFORD(args[0].c_str()[0], stoi(args[1]), stoi(args[2]));
                }
                else if (command == "FLOYD") {
                    if (args.size() != 1) throw 800;
                    if (args[0].size() != 1) throw 800;  // option must one char

                    mFLOYD(args[0].c_str()[0]);
                }
                else if (command == "SORT") {
                    if (args.size() != 4) throw 900;
                    if (!int_right(args[1])) throw 900;

                    // [O/X] [A/D] [H/M] must one char
                    if (args[0].size() != 1 || args[2].size() != 1 || args[3].size() != 1) throw 900;  

                    mSORT(args[0].c_str()[0], stoi(args[1]), args[2].c_str()[0], args[3].c_str()[0]);
                }
                else if (command == "EXIT") {
                    fout << "========EXIT========" << endl;
                    fout << "Success" << endl;
                    fout << "===================" << endl << endl;
                    break;
                }
                else {
                    throw 1000;
                }
            }
            catch (int error_code) {
                printErrorCode(error_code);
            }
        }
    }
    else {
        // Error code for command file not found
        fout << "Error: not found the command file";
    }

    //file close
    fin.close();

    return 1;
}

bool Manager::LOAD(const char* filename)
{
    // List graph LOAD
    if (string(filename) == string("graph_L.txt")) {
        ifstream input;
        input.open("graph_L.txt");
        if (!input.is_open()) throw 100;  // not exist error
        
        char g;
        input >> g;
        if (g != 'L') throw 100;    // not List graph

        //size
        int s;
        input >> s;
        delete graph;
        string line;
        graph = new ListGraph(0, s);
        getline(input, line);

        // input data
        int from = -1;
        while (getline(input, line)) {
            // empty line
            if (line.empty()) continue;

            stringstream ss(line);
            int to, w;

            if (ss >> to) {
                // two argument -> to & weight
                if (ss >> w) {
                    graph->insertEdge(from, to, w);
                }
                // one argument -> from
                else {
                    from = to;
                }
            }
        }

        input.close();
        printSuccess("LOAD", "Success");
    }
    // Matrix graph LOAD
    else if (string(filename) == string("graph_M.txt")) {
        ifstream input;
        input.open("graph_M.txt");
        if (!input.is_open()) throw 100;  // not exist error

        char g;
        input >> g;
        if (g != 'M') throw 100;    // not matrix graph
        string line;

        //size
        int s;
        input >> s;
        getline(input, line);
        delete graph;
        graph = new MatrixGraph(1, s);
        int w;

        // input data
        stringstream ss(line);
        for (int i = 0; i < s; i++) {
            getline(input, line);
            stringstream ss(line);
            for (int j = 0; j < s; j++) {
                ss >> w;
                if (w != 0) graph->insertEdge(i, j, w);
            }
        }

        printSuccess("LOAD", "Success");
    }
    // file name error
    else throw 100;

    return 1;
}

bool Manager::PRINT()
{
    if (graph == nullptr) throw 200;

    fout << "=========PRINT=========\n";
    graph->printGraph(&fout);
    fout << "=======================\n\n";
    return 1;
}

bool Manager::mBFS(char option, int vertex)
{
    // error
    if (option != 'O' && option != 'X') throw 300; // fail option
    if (graph == nullptr) throw 300;               // not exist graph
    if (!graph->validVertex(vertex)) throw 300;    // not valid vertex

    BFS(graph, option, vertex, fout);
    return 1;
}

bool Manager::mDFS(char option, int vertex)
{
    // error
    if (option != 'O' && option != 'X') throw 400; // fail option
    if (graph == nullptr) throw 400;               // not exist graph
    if (!graph->validVertex(vertex)) throw 400;    // not valid vertex

    DFS(graph, option, vertex, fout);
    return 1;
}

bool Manager::mDIJKSTRA(char option, int vertex)
{
    // error
    if (graph == nullptr) throw 600;               // not exist graph
    if (option != 'O' && option != 'X') throw 600; // fail option
    if (!graph->validVertex(vertex)) throw 600;    // not valid vertex

    Dijkstra(graph, option, vertex, fout);
    return 1;
}

bool Manager::mKRUSKAL()
{
    if (graph == nullptr) throw 500;        // not exist graph
    Kruskal(graph, fout);
    return 1;
}

bool Manager::mBELLMANFORD(char option, int start, int end)
{
    if (graph == nullptr) throw 700;
    Bellmanford(graph, option, start, end, fout);
    return 1;
}

bool Manager::mFLOYD(char option)
{
    // error
    if (graph == nullptr) throw 800;
    if (option != 'O' && option != 'X') throw 800;

    FLOYD(graph, option, fout);
    return 1;
}

bool Manager::mSORT(char option, int vertex, char order, char method)
{
    if (graph == nullptr) throw 900;               // not exist graph
    if (option != 'O' && option != 'X') throw 900; // fail option
    if (order != 'A' && order != 'D') throw 900;   // fail order
    if (method != 'H' && method != 'M') throw 900; // fail method
    if (!graph->validVertex(vertex)) throw 900;    // not valid vertex

    SORT(graph, option, vertex, order, method, fout);
    return 1;
}

//argument split function
vector<string> Manager::split(const string& line, char delim) {
    vector<string> result;
    string temp;

    for (int i = 0; i < line.length(); i++) {
        if (line[i] != delim) temp.push_back(line[i]);
        else {
            if (!temp.empty()) result.push_back(temp);
            temp.clear();
        }
    }
    if (!temp.empty()) result.push_back(temp);

    return result;
}

// is this int?
bool Manager::int_right(string test) {
    if (test.empty() || test.size() > 9) return false;
    for (int i = 0; i < test.size(); i++) {
        if (test[i] < '0' || test[i] > '9') return false;
    }

    return true;
}