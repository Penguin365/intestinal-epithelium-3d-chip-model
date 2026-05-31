#ifndef NEIGHBOUR_NUMBER_TRACKING_MODIFIER_HPP_
#define NEIGHBOUR_NUMBER_TRACKING_MODIFIER_HPP_

#include "AbstractCellBasedSimulationModifier.hpp"
#include "NodeBasedCellPopulation.hpp"

template<unsigned DIM>
class NeighbourNumberTrackingModifier : public AbstractCellBasedSimulationModifier<DIM>
{
private:
    double mInteractionRadius;

public:
    NeighbourNumberTrackingModifier();
    virtual ~NeighbourNumberTrackingModifier() {}

    void SetInteractionRadius(double radius);
    double GetInteractionRadius() const;

    void UpdateAtEndOfTimeStep(AbstractCellPopulation<DIM, DIM>& rCellPopulation) override;
    void SetupSolve(AbstractCellPopulation<DIM, DIM>& rCellPopulation, std::string outputDirectory) override;

    void OutputSimulationModifierParameters(out_stream& rParamsFile) override;
};

#include "SerializationExportWrapper.hpp"
EXPORT_TEMPLATE_CLASS_SAME_DIMS(NeighbourNumberTrackingModifier)

#endif // NEIGHBOUR_NUMBER_TRACKING_MODIFIER_HPP_
