#ifndef CHIPBOUNDARYFRICTIONFORCE_HPP_
#define CHIPBOUNDARYFRICTIONFORCE_HPP_

#include "ChasteSerialization.hpp"
#include "AbstractForce.hpp"
#include <boost/serialization/base_object.hpp>

// Define the template class
template<unsigned DIM>
class ChipBoundaryFrictionForce : public AbstractForce<DIM>
{
private:
    double mBoundaryThreshold;
    double mFrictionCoefficient;
    double mXMax;
    double mYMax;
    double mZMax;

    friend class boost::serialization::access;
    template<class Archive>
    void serialize(Archive & archive, const unsigned int version)
    {
        archive & boost::serialization::base_object<AbstractForce<DIM> >(*this);
        archive & mBoundaryThreshold;
        archive & mFrictionCoefficient;
        archive & mXMax;
        archive & mYMax;
        archive & mZMax;
    }

public:
    ChipBoundaryFrictionForce();
    virtual ~ChipBoundaryFrictionForce();

    void SetBoundaryThreshold(double threshold);
    void SetFrictionCoefficient(double coefficient);
    void SetXMax(double x_max);
    void SetYMax(double y_max);
    void SetZMax(double z_max);

    void AddForceContribution(AbstractCellPopulation<DIM>& rCellPopulation) override;

     // Declaration of OutputForceParameters
    void OutputForceParameters(out_stream& rParamsFile) override;
    
    // Destructor
    //~ChipBoundaryFrictionForce();
};

#endif // CHIPBOUNDARYFRICTIONFORCE_HPP_