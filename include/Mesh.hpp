#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

// Node in 2D space
struct Node {
    int id;
    double x, y;
};

// 4-node quadrilateral element
struct Element {
    int id;
    int nodeIDs[4];
};

class Mesh {
public:
    std::vector<Node> nodes;
    std::vector<Element> elements;

    //Read node.dat and element.dat files
    bool loadMesh(const std::string& nodeFilePath, const std::string& elemFilePath) {
        nodes.clear();
        elements.clear();

        //load nodes
        std::ifstream nodeFile(nodeFilePath);
        if (!nodeFile.is_open()) {
            std::cerr << "Error opening node file: " << nodeFilePath << std::endl;
            return false;
        }

        std::string line;
        int nodeId = 0;
        while (std::getline(nodeFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            double x, y;
            if (ss >> x >> y) {
                nodes.push_back({nodeId, x, y});
                nodeId++;
            }
        }
        nodeFile.close();

        //read elements
        std::ifstream elemFile(elemFilePath);
        if (!elemFile.is_open()) {
            std::cerr << "Error opening element file: " << elemFilePath << std::endl;
            return false;
        }

        int elemId = 0;
        while (std::getline(elemFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            int n0, n1, n2, n3;
            if (ss >> n0 >> n1 >> n2 >> n3) {
                elements.push_back({elemId, {n0, n1, n2, n3}});
                elemId++;
            }
        }
        elemFile.close();

        std::cout << "Successfully loaded mesh!" <<std::endl;
        std::cout <<"Nodes: " << nodes.size() << std::endl;
        std::cout <<"Elements: " << elements.size() << std::endl;
        return true;
    }
};