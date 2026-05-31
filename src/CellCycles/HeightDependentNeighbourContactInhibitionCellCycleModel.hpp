#ifndef HEIGHT_DEPENDENT_NEIGHBOUR_CONTACT_INHIBITION_CELL_CYCLE_MODEL_HPP_
#define HEIGHT_DEPENDENT_NEIGHBOUR_CONTACT_INHIBITION_CELL_CYCLE_MODEL_HPP_

#include "ChasteSerialization.hpp"
#include <boost/serialization/base_object.hpp>

#include "AbstractSimplePhaseBasedCellCycleModel.hpp"

/**
 * A cell cycle model where cell proliferation is inhibited
 * when the number of neighbours (stored in CellData) exceeds a threshold.
 */
class HeightDependentNeighbourContactInhibitionCellCycleModel : public AbstractSimplePhaseBasedCellCycleModel
{
private:
    friend class boost::serialization::access;

    /** Serialization */
    template<class Archive>
    void serialize(Archive & archive, const unsigned int version)
    {
        archive & boost::serialization::base_object<AbstractSimplePhaseBasedCellCycleModel>(*this);
        archive & mNeighbourThreshold;
        archive & mTargetProportion;
    }

protected:
    /** Neighbour threshold beyond which proliferation is inhibited. */
    unsigned mNeighbourThreshold;
    double mTargetProportion;

public:
    HeightDependentNeighbourContactInhibitionCellCycleModel();
    virtual ~HeightDependentNeighbourContactInhibitionCellCycleModel();

    /** Setter/getter */
    void SetNeighbourThreshold(unsigned threshold);
    unsigned GetNeighbourThreshold() const;

    void SetTargetProportion(double targetProportion);
    double GetTargetProportion() const;

    /** Override phase update function to include contact inhibition */
    void UpdateCellCyclePhase() override;
    
    void InitialiseDaughterCell() override;

    /** Return a copy of the cell cycle model */
    AbstractCellCycleModel* CreateCellCycleModel() override;

    /** Output XML parameters */
    void OutputCellCycleModelParameters(out_stream& rParamsFile) override;
};

#include "SerializationExportWrapper.hpp"
CHASTE_CLASS_EXPORT(HeightDependentNeighbourContactInhibitionCellCycleModel)

#endif // HEIGHT_DEPENDENT_NEIGHBOUR_CONTACT_INHIBITION_CELL_CYCLE_MODEL_HPP_
