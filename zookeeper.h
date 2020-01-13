//
//  zookeeper.hpp
//  Project4
//
//  Created by Sarika Tyagi on 12/6/17.
//  Copyright © 2017 Sarika Tyagi. All rights reserved.
//

#ifndef zookeeper_h
#define zookeeper_h

#include <stdio.h>
#include <iostream>
#include <iomanip>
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

using namespace std;

#endif /* zookeeper_h */

class CageNode {
    friend class Zoo;
public:
    CageNode();
    //what # cage it is
    int cageLocation;
    
    int x_cord, y_cord;
    
    //best distance from the current cage
    double cageBestDistance;
    //connected to bestdistance; the distance from whence it came
    int cageFrom;
    bool discovered = false;
    

};

class Zoo {
    friend class TSP;
public:
    
    ///PART A FXNS///
    
    //fills the undiscovered vector, reads all input
    void fillUndiscovered();
    
    //driver fxn for part A; runs Prims algorithm
    void Prim();
    
    //takes in an origin node, uses undiscovered vec to calc distances
    void calcDists(CageNode &origin);
    
    //returns the euclidean distance between two points
    double calcEuclidDistance(CageNode &a, CageNode &b);
    
    
    //prints the MST after Prim's is finished
    void printMST();
    
    ///PART B FXNS///
    void arbitraryInsertion();
    int indexToInsert;
    
    
    void getNearestNeighbor(CageNode &a);
    //TSP CalcDist that doesn't care about wild
    void calcDistsTSP(CageNode &origin);
    //bc Prims marks as discovered, goes through and marks all as undiscovered
    void markUndiscovered();
    void printTSP();
    //marks all the verts in path to undiscovered and infinity so we can run OPTMST
    void initInfinityUndiscovered();
    
    
    ///PART C FXNS///
    void OPTdriver();
    void computeDistanceMatrix();
    void genPerms();
    bool promising();
    void OPTMST();
    void calcDistOPT(CageNode &origin);
    void printOPT();
    
    ///VARIABLES///
    vector<int> bestPath;
    
    vector< vector<double> > distanceMatrix;
    vector<int> OPTpath;
    deque<int> unused;
    
    //ASK: dummy variable or linear search?
    bool OPTTSP = false;
    bool MST = false;
    CageNode *shortestDist;
    //these stores ALL nodes
    vector<CageNode> undiscovered;
    //num cages
    unsigned int numCages;
    
    //stores the best distance so far
    double bestDist;
    double currentPathDist;
    double MSTdist;
    
    int nearest;
    //stores the past path from TSP
    //use this for unvisited
    deque<int> path;
    
    

};

