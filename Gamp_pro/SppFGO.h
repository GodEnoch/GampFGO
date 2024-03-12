//Add by Ssf

#ifndef SPPFGO_H
#define SPPFGO_H

#include <bits/stdc++.h>
#include "gamp.h"

// google eigen
#include "Eigen/Eigen"
#include "Eigen/Dense"
#include "Eigen/Core"

#include "ceres/ceres.h"
// google implements commandline flags processing.
#include "gflags/gflags.h"
// google loging tools
#include "glog/logging.h"

using namespace std;
using namespace Eigen;

class SppFactorGraphOptimize {
public:
private:
	struct PseudorangeFactor {
        PseudorangeFactor(string sat_sys, Vector3d spos, double pseudorange, double var)
            :sat_sys(sat_sys), s_g_x(s_g_x), s_g_y(s_g_y), s_g_z(s_g_z), pseudorange(pseudorange), var(var) {}

        template <typename T>
        bool operator()(const T* state, T* residuals) const
        {
            T est_pseudorange;
            T delta_x = pow((state[0] - s_g_x), 2);
            T delta_y = pow((state[1] - s_g_y), 2);
            T delta_z = pow((state[2] - s_g_z), 2);
            est_pseudorange = sqrt(delta_x + delta_y + delta_z);

            double OMGE_ = 7.2921151467E-5;
            double CLIGHT_ = 299792458.0;
            est_pseudorange = est_pseudorange + OMGE_ * (s_g_x * state[1] - s_g_y * state[0]) / CLIGHT_;

            if (sat_sys == "GPS")
            {
                est_pseudorange = est_pseudorange - state[3];
            }

            else
            {
                est_pseudorange = est_pseudorange - state[4];
            }

            residuals[0] = (est_pseudorange - T(pseudorange)) / T(var);

            return true;
        }

        double s_g_x, s_g_y, s_g_z, pseudorange, var;
        std::string sat_sys; // satellite system
	};
};

#endif //SPPFGO_H