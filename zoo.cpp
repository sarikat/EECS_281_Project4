   //
//  main.cpp
//  Project4
//
//  Created by Sarika Tyagi on 12/6/17.
//  Copyright © 2017 Sarika Tyagi. All rights reserved.
//

#include <stdio.h>
#include <iostream>
#include <iomanip>
#include <getopt.h>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <stdlib.h>
#include <cassert>
#include <algorithm>
#include <fstream>
#include <queue>
#include <cmath>
#include <cctype>
#include <string.h>
#include "zookeeper.h"

void printHelp(char *argv[]) {
    cout << "Usage: " << argv[0] << " [-m resize|reserve|nosize]|-h" << endl;
    cout << "This program is to help you learn command-line processing," << endl;
    cout << "reading data into a vector, the difference between resize and reserve," << endl;
    cout << "and how to properly read until end-of-file." << endl;
    exit(0);
} //

string getMode(int argc, char * argv[]) {
    string opts;
    // These are used with getopt_long()
    opterr = true; // Give us help with errors
    int choice;
    int option_index = 0;
    option long_options[] = {
        
        { "help",    optional_argument,    nullptr, 'h'},
        { "mode",    required_argument,    nullptr, 'm'},
        { nullptr, 0,                 nullptr, '\0' }
    };
    
    while ((choice = getopt_long(argc, argv, "hm: ", long_options, &option_index)) != -1) {
        switch(choice) {
            case 'h':
                printHelp(argv);
                exit(0);
            case 'm':
                opts = optarg;
                /*
                if (opts != "MST" && opts != "FASTTSP" && opts != "OPTTSP") {
                    cerr << "Error: invalid mode " << opts << endl;
                    exit(1);
                }
                 */
                break;
                
            default:
                cerr << "Error: invalid option " << endl;
                return opts;
        } // switch
    } // while
    
    //FIX: don't know why we need this
    
    //no mode possible
    return opts;
} // getMode()


int main(int argc, char * argv[]) {
#ifdef __APPLE__
    freopen("input.txt", "r", stdin);  // Redirected input
#endif
    std::ios_base::sync_with_stdio(false);
    
    string opts = getMode(argc, argv);
    //REMEMBER TO SET BOOL MST
    Zoo zoo;
    if (opts == "MST") { zoo.MST = true;}
    else {zoo.MST = false; }
    if (opts == "OPTTSP") { zoo.OPTTSP = true; }
    else { zoo.OPTTSP = false; }
    
    
   // zoo.OPTTSP = true;

    zoo.fillUndiscovered();
    zoo.Prim();
    if (!zoo.MST) {
    zoo.arbitraryInsertion();
    }
    
    /*
    if (zoo.OPTTSP) {
        
       zoo.OPTdriver();
        zoo.printOPT();
     
        
        zoo.arbitraryInsertion();
    }
    */
    
    return 0;
}
