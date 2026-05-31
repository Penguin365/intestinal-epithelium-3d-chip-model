/*
 * Created by Yue Wang
 */

#include "NeighbourNumberTrackingModifier.hpp"
#include "NodeBasedCellPopulation.hpp"

template<unsigned DIM>
NeighbourNumberTrackingModifier<DIM>::NeighbourNumberTrackingModifier()
    : AbstractCellBasedSimulationModifier<DIM>(),
      mInteractionRadius(1.5)
{
}

template<unsigned DIM>
void NeighbourNumberTrackingModifier<DIM>::SetInteractionRadius(double radius)
{
    mInteractionRadius = radius;
}

template<unsigned DIM>
double NeighbourNumberTrackingModifier<DIM>::GetInteractionRadius() const
{
    return mInteractionRadius;
}

template<unsigned DIM>
void NeighbourNumberTrackingModifier<DIM>::UpdateAtEndOfTimeStep(AbstractCellPopulation<DIM, DIM>& rCellPopulation)
{
    rCellPopulation.Update();

    NodeBasedCellPopulation<DIM>* p_node_pop = dynamic_cast<NodeBasedCellPopulation<DIM>*>(&rCellPopulation);

    if (p_node_pop == nullptr)
    {
        EXCEPTION("NeighbourNumberTrackingModifier requires a NodeBasedCellPopulation.");
    }

    for (typename AbstractCellPopulation<DIM>::Iterator cell_iter = rCellPopulation.Begin();
         cell_iter != rCellPopulation.End();
         ++cell_iter)
    {
        unsigned index = rCellPopulation.GetLocationIndexUsingCell(*cell_iter);
        std::set<unsigned> neighbours = p_node_pop->GetNodesWithinNeighbourhoodRadius(index, mInteractionRadius);
        (*cell_iter)->GetCellData()->SetItem("neighbour_count", static_cast<double>(neighbours.size()));
    }
}

template<unsigned DIM>
void NeighbourNumberTrackingModifier<DIM>::SetupSolve(AbstractCellPopulation<DIM, DIM>& rCellPopulation, std::string)
{
    UpdateAtEndOfTimeStep(rCellPopulation);
}

template<unsigned DIM>
void NeighbourNumberTrackingModifier<DIM>::OutputSimulationModifierParameters(out_stream& rParamsFile)
{
    *rParamsFile << "\t\t<InteractionRadius>" << mInteractionRadius << "</InteractionRadius>\n";
    AbstractCellBasedSimulationModifier<DIM>::OutputSimulationModifierParameters(rParamsFile);
}

template class NeighbourNumberTrackingModifier<1>;
template class NeighbourNumberTrackingModifier<2>;
template class NeighbourNumberTrackingModifier<3>;
