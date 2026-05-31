#ifndef FORCESTRACKINGMODIFIER_HPP_
#define FORCESTRACKINGMODIFIER_HPP_

#include "ChasteSerialization.hpp"
#include "AbstractCellBasedSimulationModifier.hpp"

template<unsigned DIM>
class ForcesTrackingModifier : public AbstractCellBasedSimulationModifier<DIM>
{
public:
    ForcesTrackingModifier();
    virtual ~ForcesTrackingModifier() {}

    void UpdateAtEndOfTimeStep(AbstractCellPopulation<DIM, DIM>& rCellPopulation) override;
    void SetupSolve(AbstractCellPopulation<DIM, DIM>& rCellPopulation, std::string outputDirectory) override;
    void OutputSimulationModifierParameters(out_stream& rParamsFile) override;
};

#endif /* FORCESTRACKINGMODIFIER_HPP_ */