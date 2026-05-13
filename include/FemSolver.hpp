#pragma once
#include <Eigen/Dense>
#include "Mesh.hpp"

class FemSolver {
public:
    Mesh& mesh;
    Eigen::MatrixXd K;     // Stiffness matrix
    Eigen::VectorXd F;     // Load Vector
    Eigen::VectorXd phi;   // Solution

    FemSolver(Mesh& m) : mesh(m) {
        int n = mesh.nodes.size();
        K = Eigen::MatrixXd::Zero(n, n);
        F = Eigen::VectorXd::Zero(n);
        phi = Eigen::VectorXd::Zero(n);
    }
    
    void assemble() {
        double gp[2] = {-0.577350269, 0.577350269};
        double w[2] = {1.0, 1.0};

        for (const auto& elem : mesh.elements) {
            Eigen::Matrix4d Ke = Eigen::Matrix4d::Zero(); //Local stiffness

            for(int i = 0; i <2; ++i) {
                for (int j = 0; j <2; ++j) {
                    double xi = gp[i];
                    double eta = gp[j];

                    double dNdxi[4] = {-0.25 * (1 - eta), 0.25 * (1 - eta), 0.25 * (1 + eta), -0.25 * (1 + eta)};
                    double dNdeta[4] = {-0.25 * (1 - xi), -0.25 * (1 + xi), 0.25 * (1 + xi), 0.25 * (1 - xi)};

                    double dxdi = 0, dydi = 0, dxdeta = 0, dydeta = 0;
                    for (int n = 0; n < 4; ++n) {
                        double x = mesh.nodes[elem.nodeIDs[n]].x;
                        double y = mesh.nodes[elem.nodeIDs[n]].y;
                        dxdi += dNdxi[n] * x;
                        dydi += dNdxi[n] * y;
                        dxdeta += dNdeta[n] * x;
                        dydeta += dNdeta[n] * y;
                    }

                    double detJ = dxdi * dydeta - dxdeta * dydi;
                    double invJ11 = dydeta / detJ;
                    double invJ12 = -dydi / detJ;
                    double invJ21 = -dxdeta / detJ;
                    double invJ22 = dxdi / detJ;

                    for (int row = 0; row < 4; ++row) {
                        double dNidx = dNdxi[row] * invJ11 + dNdeta[row] * invJ21;
                        double dNidy = dNdxi[row] * invJ12 + dNdeta[row] * invJ22;
                        for (int col = 0; col < 4; ++col) {
                            double dNjdx = dNdxi[col] * invJ11 + dNdeta[col] * invJ21;
                            double dNjdy = dNdxi[col] * invJ12 + dNdeta[col] * invJ22;
                            Ke(row, col) += (dNidx * dNjdx + dNidy * dNjdy) * detJ * w[i] * w[j];
                        }
                    }

                }
            }
            for (int row = 0; row < 4; ++row) {
                for (int col = 0; col < 4; ++col) {
                    int globalRow = elem.nodeIDs[row];
                    int globalCol = elem.nodeIDs[col];
                    K(globalRow, globalCol) += Ke(row, col);
                }
            }

        }
    }

void applyBC() {
        double yMin = 0.0;
        double yMax = 1.0; 

        for (int i = 0; i < mesh.nodes.size(); ++i) {
            double y = mesh.nodes[i].y;

            if (std::abs(y - yMin) < 1e-6 || std::abs(y - yMax) < 1e-6) {
                // Zero the row
                K.row(i).setZero();
                // Zero the column to keep matrix healthy (optional but recommended)
                //K.col(i).setZero(); 
                
                K(i, i) = 1.0;
                
                if (std::abs(y - yMax) < 1e-6) {
                    F(i) = 1.0; 
                } else {
                    F(i) = 0.0; 
                }
            }
        }
    } // End of applyBC

    void solve() {
        // Use a more robust solver for sparse-like matrices
        phi = K.fullPivLu().solve(F); 
    }
};