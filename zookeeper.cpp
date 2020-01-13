//
//  zookeeper.cpp
//  Project4
//
//  Created by Sarika Tyagi on 12/6/17.
//  Copyright © 2017 Sarika Tyagi. All rights reserved.
//

#include "zookeeper.h"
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


CageNode::CageNode() : cageLocation(0), x_cord(0), y_cord(0), cageBestDistance(numeric_limits<double>::infinity()), cageFrom(0), discovered(false) {}


void Zoo::fillUndiscovered() {
    
    unsigned int cageNum = 0;
    //for the x, y coordinates
    int x = 0;
    int y = 0;
    
    
    //get num cages
    cin >> x;
    numCages = x;
    
    //while we can get x and y coordinates
    while (cin >> x >> y) {
        //init CageNode obj
        CageNode toInsert;
        

        //init location
        toInsert.cageLocation = cageNum;
        toInsert.x_cord = x;
        toInsert.y_cord = y;
        toInsert.discovered = false;
        
        //set the rest of the vars to infinity
        toInsert.cageBestDistance = numeric_limits<double>::infinity();
        toInsert.cageFrom = numeric_limits<unsigned int>::infinity();
        if (cageNum == 0) {
            toInsert.cageBestDistance = 0;
        }
        //push back into undiscovered vec
        undiscovered.push_back(toInsert);

        //increment for the next cage
        ++cageNum;
        
    }
    
}

void Zoo::Prim() {
    
    //first run
   // undiscovered[0].cageBestDistance = 0;
    //stores the first cage
    
    if (undiscovered.empty()) {
        CageNode dummy;
        undiscovered.push_back(dummy);
    }
    
    shortestDist = &(*undiscovered.begin());
    shortestDist->discovered = true;
    
    if (MST) {
    calcDists(*shortestDist);
    }
    else { calcDistsTSP(*shortestDist); }
    unsigned int counter = 0;
    
    
    while (counter < numCages) {
        
        
        //linear search for the min distance
       // origin = undiscovered[0];
        //int index = 0;
        for (size_t i = 1; i < undiscovered.size(); i++) {
            if (!undiscovered[i].discovered) {
                if (undiscovered[i].cageBestDistance != numeric_limits<double>::infinity() && undiscovered[i].cageBestDistance != 0) {
                    if (shortestDist->discovered == true || shortestDist->cageBestDistance == 0 || undiscovered[i].cageBestDistance < shortestDist->cageBestDistance) {
                shortestDist = &undiscovered[i];
                //index = static_cast<int>(i);
                    }
            }
            }
        }
        
        
        //mark the next smallest as discovered
        shortestDist->discovered = true;
        
        if (MST) {
        calcDists(*shortestDist);
        }
        else { calcDistsTSP(*shortestDist); }
        counter++;
    }
    //print MST
    printMST();
    
}

void Zoo::printMST() {
    //calculate and print all weights
    double weight = 0;
    if (MST) {
        for (size_t i = 0; i < undiscovered.size(); i++) {
        weight += undiscovered[i].cageBestDistance;
        }
    }
    else {
        for (size_t i = 0; i < undiscovered.size(); i++) {
            weight += undiscovered[i].cageBestDistance;
        }
    }
    bestDist = weight;

    if (MST) {
    cout << setprecision(2) << fixed << weight << '\n';
    
    //print out all pairs of vertices
    for (size_t j = 0; j < undiscovered.size(); ++j) {
        //only print pairs that are (lower, higher)
        if (undiscovered[j].cageLocation > undiscovered[j].cageFrom) {
            cout << undiscovered[j].cageFrom << " " << undiscovered[j].cageLocation << '\n';
        }
        else if (undiscovered[j].cageLocation < undiscovered[j].cageFrom) {
            cout << undiscovered[j].cageLocation << " " << undiscovered[j].cageFrom << '\n';
            
            }
        }
    }
}



void Zoo::calcDists(CageNode &origin) {
    /*
    if (OPTTSP) {
        for (size_t i = 0; i < undiscovered.size(); i++) {
            if (!undiscovered[i].discovered) {
                double dist = calcEuclidDistance(undiscovered[i], origin);
                if (undiscovered[i].cageBestDistance == numeric_limits<double>::infinity() || undiscovered[i].cageBestDistance == 0 ) {
                    undiscovered[i].cageBestDistance = dist;
                    undiscovered[i].cageFrom = origin.cageLocation;
                }
                else {
                    if (dist <= undiscovered[i].cageBestDistance) {
                        undiscovered[i].cageBestDistance = dist;
                        undiscovered[i].cageFrom = origin.cageLocation;
                    }
                }
                if ((shortestDist->discovered) || (shortestDist->cageBestDistance == 0 || shortestDist->cageBestDistance == numeric_limits<double>::infinity()) || dist < shortestDist->cageBestDistance ) {
                    shortestDist = &undiscovered[i];
                }
                
            }
        }
    }
    
    */
    if (OPTTSP) {
        for (size_t i = 0; i < unused.size(); i++) {
            if (!undiscovered[unused[i]].discovered) {
                double dist = distanceMatrix[unused[i]][origin.cageLocation];
                
                //calcEuclidDistance(undiscovered[unused[i]], origin);
                if (undiscovered[unused[i]].cageBestDistance == numeric_limits<double>::infinity() || undiscovered[unused[i]].cageBestDistance == 0 ) {
                    undiscovered[unused[i]].cageBestDistance = dist;
                    undiscovered[unused[i]].cageFrom = origin.cageLocation;
                }
                else {
                    if (dist <= undiscovered[unused[i]].cageBestDistance) {
                        undiscovered[unused[i]].cageBestDistance = dist;
                        undiscovered[unused[i]].cageFrom = origin.cageLocation;
                    }
                }
                if ((shortestDist->discovered) || (shortestDist->cageBestDistance == 0 || shortestDist->cageBestDistance == numeric_limits<double>::infinity()) || dist < shortestDist->cageBestDistance ) {
                    shortestDist = &undiscovered[unused[i]];
                }
                
            }
        }
    }
     
    else {
    //origin is on the border
    if ((origin.x_cord == 0 && origin.y_cord <= 0) || (origin.y_cord == 0 && origin.x_cord <= 0)) {
        for (size_t i = 0; i < undiscovered.size(); i++) {
            if (!undiscovered[i].discovered) {
                double dist = calcEuclidDistance(origin, undiscovered[i]);
                if (undiscovered[i].cageBestDistance == numeric_limits<double>::infinity() || undiscovered[i].cageBestDistance == 0 ) {
                    undiscovered[i].cageBestDistance = dist;
                    undiscovered[i].cageFrom = origin.cageLocation;
            
                    }
            //we have a distance already, we need to see if it's better
                else {
                    if (dist <= undiscovered[i].cageBestDistance) {
                    undiscovered[i].cageBestDistance = dist;
                    undiscovered[i].cageFrom = origin.cageLocation;
                    }
                }
                
                
                if ((shortestDist->discovered) || (shortestDist->cageBestDistance == 0 || shortestDist->cageBestDistance == numeric_limits<double>::infinity()) || dist < shortestDist->cageBestDistance ) {
                    shortestDist = &undiscovered[i];
                }
            }
        }
    }
    
    //origin is in the non wild area
    else if (origin.x_cord > 0 || origin.y_cord > 0) {
        for (size_t i = 0; i < undiscovered.size(); i++) {
            //if we have a valid cage to get to
            if (!undiscovered[i].discovered) {
                double dist = calcEuclidDistance(origin, undiscovered[i]);
                if (!(undiscovered[i].x_cord < 0 && undiscovered[i].y_cord < 0)) {
                    if (undiscovered[i].cageBestDistance == numeric_limits<double>::infinity() || undiscovered[i].cageBestDistance == 0) {
                        undiscovered[i].cageBestDistance = dist;
                        undiscovered[i].cageFrom = origin.cageLocation;
                    }
                
                    else {
                    //DEBUG: DOES DOING <= SCREW STUFF UP?
                        if (dist <= undiscovered[i].cageBestDistance) {
                        undiscovered[i].cageBestDistance = dist;
                        undiscovered[i].cageFrom = origin.cageLocation;
                            }
                    }
                    if ((shortestDist->discovered) || (shortestDist->cageBestDistance == 0 || shortestDist->cageBestDistance == numeric_limits<double>::infinity()) || dist < shortestDist->cageBestDistance ) {
                        shortestDist = &undiscovered[i];
                    }
                }
            }
        }
    }
    
    //origin is in the wild area
    else if (origin.x_cord < 0 && origin.y_cord < 0) {
        for (size_t i = 0; i < undiscovered.size(); i++) {
            //if we have a valid cage to get to
            if (!undiscovered[i].discovered) {
                double dist = calcEuclidDistance(origin, undiscovered[i]);
                if (undiscovered[i].x_cord <= 0 && undiscovered[i].y_cord <= 0) {
                    if (undiscovered[i].cageBestDistance == numeric_limits<double>::infinity() || undiscovered[i].cageBestDistance == 0) {
                        undiscovered[i].cageBestDistance = dist;
                        undiscovered[i].cageFrom = origin.cageLocation;
                    
                    }
                    else {
                        if (dist <= undiscovered[i].cageBestDistance || undiscovered[i].cageBestDistance == 0) {
                            undiscovered[i].cageBestDistance = dist;
                            undiscovered[i].cageFrom = origin.cageLocation;
                        }
                    }
                if ((shortestDist->discovered) || (shortestDist->cageBestDistance == 0 || shortestDist->cageBestDistance == numeric_limits<double>::infinity()) || dist < shortestDist->cageBestDistance ) {
                        shortestDist = &undiscovered[i];
                    }
                }
            }
        }
    }
    }
}

void Zoo::calcDistsTSP(CageNode &origin) {
    for (size_t i = 0; i < undiscovered.size(); i++) {
        if (!undiscovered[i].discovered) {
            double dist = calcEuclidDistance(origin, undiscovered[i]);
            if ((shortestDist->discovered) || (shortestDist->cageBestDistance == 0 || shortestDist->cageBestDistance == numeric_limits<double>::infinity()) || dist < shortestDist->cageBestDistance ) {
                shortestDist = &undiscovered[i];
            }
            if (undiscovered[i].cageBestDistance == 0 || undiscovered[i].cageBestDistance == numeric_limits<double>::infinity() || dist < undiscovered[i].cageBestDistance) {
                undiscovered[i].cageBestDistance = dist;
                undiscovered[i].cageFrom = origin.cageLocation;
            }
        }
    }
}



double Zoo::calcEuclidDistance(CageNode &a, CageNode &b) {
    double xDiff = 0;
    xDiff = a.x_cord - b.x_cord;
    
    double yDiff = 0;
    yDiff = a.y_cord - b.y_cord;
    
    xDiff *= xDiff;
    yDiff *= yDiff;
    double distance = sqrt(xDiff + yDiff);
    return distance;
}

void Zoo::arbitraryInsertion() {
    //mark all cages as undiscovered except cage 0
    markUndiscovered();
    //form path with just i
    path.push_back(0);
    
    //find minimal dist between cage 0 and the nearest vertex - O(n)
    getNearestNeighbor(undiscovered[0]);
    
    //add that to the path
    path.push_back(nearest);
    
    //mark as discovered
    undiscovered[nearest].discovered = true;
    
    //push back 0 again
    path.push_back(0);
    
    currentPathDist = -1;
    
    indexToInsert = -1;
    for (size_t k = 1; k < undiscovered.size(); k++) {
        double cur_dist = 0;
        currentPathDist = -1;
        if (!undiscovered[k].discovered) {
        for (size_t j = 0; j < path.size() - 1; j++) {
                cur_dist = calcEuclidDistance(undiscovered[k], undiscovered[path[j]]) + calcEuclidDistance(undiscovered[k], undiscovered[path[j+1]]) - calcEuclidDistance(undiscovered[path[j]], undiscovered[path[j+1]]);
                if (currentPathDist == -1 || cur_dist < currentPathDist) {
                    currentPathDist = cur_dist;
                    indexToInsert = static_cast<int>(j);
                }
            }
        
        //insert here
        undiscovered[k].discovered = true;
            undiscovered[k].cageBestDistance = calcEuclidDistance(undiscovered[path[indexToInsert]], undiscovered[k]);
            undiscovered[k].cageFrom = path[indexToInsert];
            undiscovered[path[indexToInsert + 1]].cageBestDistance = calcEuclidDistance(undiscovered[path[indexToInsert + 1]], undiscovered[k]);
            undiscovered[path[indexToInsert + 1]].cageFrom = undiscovered[k].cageLocation;
        path.insert(path.begin() + indexToInsert + 1, static_cast<int>(k));

        }
        
    }
    
    printTSP();
    
}


void Zoo::printTSP() {
    double weight = 0;
    for (size_t i = 0; i < path.size() - 1; i++) {
        //weight += undiscovered[path[i]].cageBestDistance;
        
         weight += calcEuclidDistance(undiscovered[path[i]], undiscovered[path[i + 1]]);
    }
    
    //add edge from last to first
   
    bestDist = weight;
    //if (!OPTTSP) {
    cout << setprecision(2) << fixed << weight << '\n';
    
    for (size_t k = 0; k < path.size() - 2; k++) {
        cout << path[k] << " ";
    }
    cout << path[path.size() - 2];
    //cout << '\n';
    //}
}




void Zoo::getNearestNeighbor(CageNode &a) {
    
    nearest = -1;
    
    for (size_t i = 0; i < undiscovered.size(); i++) {
        if (!undiscovered[i].discovered) {
            double dist = calcEuclidDistance(a, undiscovered[i]);
            if (undiscovered[i].cageBestDistance == 0 || undiscovered[i].cageBestDistance == numeric_limits<double>::infinity()) {
                undiscovered[i].cageBestDistance = dist;
                undiscovered[i].cageFrom = a.cageLocation;
            }
            else if (dist < undiscovered[i].cageBestDistance) {
                undiscovered[i].cageBestDistance = dist;
                undiscovered[i].cageFrom = a.cageLocation;
            }
        
            if (nearest == -1 || (undiscovered[nearest].cageBestDistance > dist)) {
                //nearestNeighbor =  undiscovered[i];
                nearest = static_cast<int>(i);
            }
        }
    }
    
    //by here, you have updated nearest to the index in the undiscovered vec of the nearest index
}



void Zoo::markUndiscovered() {
    for (size_t i = 1; i < undiscovered.size(); i++) {
        undiscovered[i].discovered = false;
    }
}


void Zoo::computeDistanceMatrix() {
    
    //resize the distance matrix
    distanceMatrix.resize(undiscovered.size());
    for (size_t i = 0; i < distanceMatrix.size(); i++) {
        distanceMatrix[i].resize(undiscovered.size());
    }
    
    for (size_t i = 0; i < undiscovered.size(); i++) {
        for (size_t j = 0; j < undiscovered.size(); j++) {
            if (i != j) {
            distanceMatrix[i][j] = calcEuclidDistance(undiscovered[i], undiscovered[j]);
            }
            else {
                distanceMatrix[i][j] = 0;
            }
        }
    }
}



void Zoo::OPTdriver() {
   //we have already run nearest insertion
    //should copy path
    computeDistanceMatrix();
    unused.assign(path.begin(), path.end());
    currentPathDist = 0;
    
    OPTpath.push_back(unused.front());
    unused.pop_front();
    unused.pop_back();
    
    genPerms();
    
    //reassgin optpath
    printOPT();
}


void Zoo::genPerms() {
    //YOU WANT TO HAVE POPPED OFF LOCATION 0 FROM THE DEQUE AND PUT IT IN THE OPTPATH BY THIS POINT
    if (unused.empty()) {
        
        if (currentPathDist + distanceMatrix[OPTpath.back()][OPTpath.front()] < bestDist) {
            bestDist = currentPathDist + distanceMatrix[OPTpath.back()][OPTpath.front()];
            bestPath = OPTpath;
            return;
        }
    }
    if (!promising()) {
        return;
    }
    for (size_t i = 0; i < unused.size(); i++) {
        undiscovered[unused.front()].cageBestDistance = distanceMatrix[undiscovered[unused.front()].cageLocation][OPTpath.back()];
        OPTpath.push_back(unused.front());
        unused.pop_front();
        currentPathDist += distanceMatrix[OPTpath.back()][OPTpath[OPTpath.size() - 2]];
        
        genPerms();
        
        unused.push_back(OPTpath.back());
        OPTpath.pop_back();
        currentPathDist -= distanceMatrix[unused.back()][OPTpath.back()];
    }
}

bool Zoo::promising() {
    //given the path you have so far, add the MST of the remaining unvisited vertices
    //construct an MST out of path because thats what you're popping out of
    if (currentPathDist > bestDist) { return false; }
    OPTMST();
    if (currentPathDist + MSTdist < bestDist) { return true; }
    return false;
}

void Zoo::initInfinityUndiscovered() {
    for (size_t i = 0; i < unused.size(); i++) {
        undiscovered[unused[i]].discovered = false;
        undiscovered[unused[i]].cageBestDistance = numeric_limits<double>::infinity();
        undiscovered[unused[i]].cageFrom = -1;
        
    }
    
}


void Zoo::OPTMST() {
    //use the verts in path and construct an MST out of those
    //make sure everything is marked as undiscovered besides what's in the path
    //everything in the path should be marked as undiscovered!!
    initInfinityUndiscovered();
    //CageNode *cur;
    MSTdist = 0;
    //start with the first location in the list, init those distances
    undiscovered[*unused.begin()].discovered = true;
    undiscovered[*unused.begin()].cageBestDistance = 0;
    shortestDist = &undiscovered[*unused.begin()];
    //calcDistOPT(*shortestDist);
    calcDists(*shortestDist);
    
  
        //calculate distances
    int counter = 1;
    while (counter < static_cast<int>(unused.size())) {

        //linear search for the min distance
        // origin = undiscovered[0];
        //int index = 0;
        for (size_t i = 1; i < unused.size(); i++) {
            if (!undiscovered[unused[i]].discovered) {
                if (undiscovered[unused[i]].cageBestDistance != numeric_limits<double>::infinity() && undiscovered[unused[i]].cageBestDistance != 0) {
                    if (shortestDist->discovered == true || shortestDist->cageBestDistance == 0 || undiscovered[unused[i]].cageBestDistance < shortestDist->cageBestDistance) {
                        shortestDist = &undiscovered[unused[i]];
                    }
                }
            }
        }
        MSTdist += shortestDist->cageBestDistance;
        //mark the next smallest as discovered
        shortestDist->discovered = true;
        //calcDistOPT(*shortestDist);
        calcDists(*shortestDist);
        counter++;
    }
   // MSTdist += shortestDist->cageBestDistance;
}
    


void Zoo::calcDistOPT(CageNode &origin) {
    if (unused.empty()) {return; }
    for (size_t i = 0; i < unused.size(); i++) {
        if (!undiscovered[unused[i]].discovered) {
            
            if ((shortestDist->discovered) || (shortestDist->cageBestDistance == 0) || (shortestDist->cageBestDistance == numeric_limits<double>::infinity()) || distanceMatrix[origin.cageLocation][i] < shortestDist->cageBestDistance) {
                shortestDist = &undiscovered[path[i]];
            }
            
            //cur = &undiscovered[path[i]];
            if (undiscovered[unused[i]].cageBestDistance == 0 || undiscovered[unused[i]].cageBestDistance == numeric_limits<double>::infinity() || undiscovered[unused[i]].cageBestDistance > distanceMatrix[origin.cageLocation][unused[i]]) {
                undiscovered[unused[i]].cageBestDistance = distanceMatrix[origin.cageLocation][unused[i]];
                
                undiscovered[origin.cageLocation].cageFrom = origin.cageLocation;
            }
        }
    }
}

void Zoo::printOPT() {
    //bestDist += distanceMatrix[path[path.size() - 2]][path.front()];
    cout << setprecision(2) << fixed << bestDist << '\n';
    
    for (size_t i = 0; i < bestPath.size() - 1; i++) {
        cout << bestPath[i] << " ";
    }
    cout << bestPath[bestPath.size() - 1];
   //cout << '\n';

}

