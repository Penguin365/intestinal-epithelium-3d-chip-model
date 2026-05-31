/*
 * Created by Yue Wang
 */

#include "ChipBoundaryFrictionForce.hpp"
#include "AbstractCellPopulation.hpp"
#include "NodeBasedCellPopulation.hpp"
#include "Node.hpp"
#include "Cell.hpp"
#include "Debug.hpp"
#include "CellData.hpp"
#include <algorithm>
#include "ChasteSerialization.hpp"

// Constructor
template<unsigned DIM>
ChipBoundaryFrictionForce<DIM>::ChipBoundaryFrictionForce()
    : AbstractForce<DIM>(),
      mBoundaryThreshold(0.5),
      mFrictionCoefficient(1.0),
      mXMax(9),
      mYMax(5),
      mZMax(5)
{
}

// Destructor
template<unsigned DIM>
ChipBoundaryFrictionForce<DIM>::~ChipBoundaryFrictionForce()
{
}

template<unsigned DIM>
void ChipBoundaryFrictionForce<DIM>::AddForceContribution(AbstractCellPopulation<DIM>& rCellPopulation)
{
    assert(dynamic_cast<NodeBasedCellPopulation<DIM>*>(&rCellPopulation) != nullptr);

    NodeBasedCellPopulation<DIM>* p_static_cast_cell_population = static_cast<NodeBasedCellPopulation<DIM>*>(&rCellPopulation);
    p_static_cast_cell_population->Update();

    // Define domain dimensions
    double x_min = 0.5, x_max = mXMax - 0.5;//x_max = 17.5;
    double y_min = 0.5, y_max = mYMax - 0.5;//y_max = 9.5;
    double z_min = 0.5, z_max = mZMax - 0.5;//z_max = 9.5;

    for (typename AbstractCellPopulation<DIM>::Iterator cell_iter = rCellPopulation.Begin();
         cell_iter != rCellPopulation.End();
         ++cell_iter)
    {
        unsigned node_index = rCellPopulation.GetLocationIndexUsingCell(*cell_iter);
        Node<DIM>* p_node = rCellPopulation.GetNode(node_index);
        const c_vector<double, DIM>& cell_position = p_node->rGetLocation();

        double boundary_weight = 0.0;

        double dist_x_min = cell_position[0] - x_min;
        double dist_x_max = x_max - cell_position[0];
        double dist_z_min = cell_position[2] - z_min;
        double dist_z_max = z_max - cell_position[2];
        //boundary_weight = std::min({dist_x_min, dist_x_max});
        boundary_weight = std::min({dist_x_min, dist_x_max, dist_z_min, dist_z_max});
        //boundary_weight = std::min({dist_x_min, dist_x_max, dist_y_min, dist_y_max, dist_z_min, dist_z_max});

        // Normalize the boundary_weight: 1 at the boundary, 0 away from the boundary
        boundary_weight = std::max(0.0, 1.0 - boundary_weight / mBoundaryThreshold);

        c_vector<double, DIM> friction_force = zero_vector<double>(DIM);

        // Apply friction force if boundary_weight > 0
        if (boundary_weight > 0.0)
        {
            friction_force[1] = -mFrictionCoefficient * boundary_weight;
            
        }
        else
        {
            friction_force[1] = 0.0;
        }

        p_node->AddAppliedForceContribution(friction_force);
        cell_iter->GetCellData()->SetItem("BoundaryFrictionForceX", friction_force[0]);
        cell_iter->GetCellData()->SetItem("BoundaryFrictionForceY", friction_force[1]);
        cell_iter->GetCellData()->SetItem("BoundaryFrictionForceZ", friction_force[2]);
        
    }
}

// Set BoundaryThreshold
template<unsigned DIM>
void ChipBoundaryFrictionForce<DIM>::SetBoundaryThreshold(double threshold)
{
    mBoundaryThreshold = threshold;
}

// Set FrictionCoefficient
template<unsigned DIM>
void ChipBoundaryFrictionForce<DIM>::SetFrictionCoefficient(double coefficient)
{
    mFrictionCoefficient = coefficient;
}

// Set XMax
template<unsigned DIM>
void ChipBoundaryFrictionForce<DIM>::SetXMax(double x_max)
{
    mXMax = x_max;
}

// Set YMax
template<unsigned DIM>
void ChipBoundaryFrictionForce<DIM>::SetYMax(double y_max)
{
    mYMax = y_max;
}

// Set ZMax
template<unsigned DIM>
void ChipBoundaryFrictionForce<DIM>::SetZMax(double z_max)
{
    mZMax = z_max;
}

template<unsigned DIM>
void ChipBoundaryFrictionForce<DIM>::OutputForceParameters(out_stream& rParamsFile)
{
    *rParamsFile << "\t\t\t<BoundaryThreshold>" << mBoundaryThreshold << "</BoundaryThreshold>\n";
    *rParamsFile << "\t\t\t<FrictionCoefficient>" << mFrictionCoefficient << "</FrictionCoefficient>\n";
    *rParamsFile << "\t\t\t<XMax>" << mXMax << "</XMax>\n";
    *rParamsFile << "\t\t\t<YMax>" << mYMax << "</YMax>\n";
    *rParamsFile << "\t\t\t<ZMax>" << mZMax << "</ZMax>\n";

    AbstractForce<DIM>::OutputForceParameters(rParamsFile);
}


// Explicit instantiation
template class ChipBoundaryFrictionForce<1>;
template class ChipBoundaryFrictionForce<2>;
template class ChipBoundaryFrictionForce<3>;
