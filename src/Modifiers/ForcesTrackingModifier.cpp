/*
 * Created by Yue Wang
 */

#include "ForcesTrackingModifier.hpp"
#include "Cell.hpp"
#include "CellData.hpp"
#include "Debug.hpp"

template<unsigned DIM>
ForcesTrackingModifier<DIM>::ForcesTrackingModifier()
    : AbstractCellBasedSimulationModifier<DIM>()
{
}

template<unsigned DIM>
void ForcesTrackingModifier<DIM>::UpdateAtEndOfTimeStep(AbstractCellPopulation<DIM, DIM>& rCellPopulation)
{
    // Nothing needed here for now — all friction force data is already set by the force class
}

template<unsigned DIM>
void ForcesTrackingModifier<DIM>::SetupSolve(AbstractCellPopulation<DIM, DIM>& rCellPopulation, std::string outputDirectory)
{
    for (typename AbstractCellPopulation<DIM>::Iterator cell_iter = rCellPopulation.Begin();
         cell_iter != rCellPopulation.End();
         ++cell_iter)
    {
        // Boundary friction force
        cell_iter->GetCellData()->SetItem("BoundaryFrictionForceX", 0.0);
        cell_iter->GetCellData()->SetItem("BoundaryFrictionForceY", 0.0);
        cell_iter->GetCellData()->SetItem("BoundaryFrictionForceZ", 0.0);

        // Epithelial polarisation force
        cell_iter->GetCellData()->SetItem("EpithelialPolarisationForceX", 0.0);
        cell_iter->GetCellData()->SetItem("EpithelialPolarisationForceY", 0.0);
        cell_iter->GetCellData()->SetItem("EpithelialPolarisationForceZ", 0.0);
        cell_iter->GetCellData()->SetItem("EpithelialPolarisationForceMagnitude", 0.0);

        // Epithelial spring force
        cell_iter->GetCellData()->SetItem("EpithelialSpringForceX", 0.0);
        cell_iter->GetCellData()->SetItem("EpithelialSpringForceY", 0.0);
        cell_iter->GetCellData()->SetItem("EpithelialSpringForceZ", 0.0);
        cell_iter->GetCellData()->SetItem("EpithelialSpringForceMagnitude", 0.0);

        // Net force
        cell_iter->GetCellData()->SetItem("NetForceX", 0.0);
        cell_iter->GetCellData()->SetItem("NetForceY", 0.0);
        cell_iter->GetCellData()->SetItem("NetForceZ", 0.0);
        cell_iter->GetCellData()->SetItem("NetForceMagnitude", 0.0);

    }
}

template<unsigned DIM>
void ForcesTrackingModifier<DIM>::OutputSimulationModifierParameters(out_stream& rParamsFile)
{
    AbstractCellBasedSimulationModifier<DIM>::OutputSimulationModifierParameters(rParamsFile);
}

// Explicit instantiation
template class ForcesTrackingModifier<1>;
template class ForcesTrackingModifier<2>;
template class ForcesTrackingModifier<3>;