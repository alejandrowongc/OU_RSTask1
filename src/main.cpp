#include <iostream>
#include <fstream>
#include <iomanip>
#include "Mesh.hpp"
#include "FemSolver.hpp"

int main() {
    Mesh mesh;
    if (!mesh.loadMesh("input/node.dat", "input/element.dat")) return 1;

    FemSolver solver(mesh);
    
    std::cout << "Assembling Matrix..." << std::endl;
    solver.assemble();

    std::cout << "Applying Boundary Conditions ... " <<std::endl;
    solver.applyBC();

    std::cout << "Solving System..." << std::endl;
    solver.solve();

    std::cout << "Done! Solution at Node 0: " << solver.phi[0] << std::endl;

    std::cout << "\n--- Results ---" << std::endl;
    for (int i = 0; i < 100; i += 10) {
        std::cout << "Node " << i << " | y: " << mesh.nodes[i].y
        << " | Phi: " << solver.phi(i) << std::endl;
    }

    std::ofstream outFile("B4_task_results.csv");
if (outFile.is_open()) {
    outFile << "id,x,y,phi\n";
    for (int i = 0; i < (int)mesh.nodes.size(); ++i) {
        outFile << i << "," 
                << mesh.nodes[i].x << "," 
                << mesh.nodes[i].y << "," 
                << std::fixed << std::setprecision(6) << solver.phi(i) << "\n";
    }
    outFile.close();
    std::cout << "\nResults successfully saved to B4_task_results.csv" << std::endl;
} else {
    std::cerr << "Error: Could not create output file." << std::endl;
}

    return 0;
}