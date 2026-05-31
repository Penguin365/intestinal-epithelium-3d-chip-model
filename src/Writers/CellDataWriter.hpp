#ifndef CELL_DATA_WRITER_HPP_
#define CELL_DATA_WRITER_HPP_

#include "AbstractCellWriter.hpp"
#include "ChasteSerialization.hpp"
#include <boost/serialization/base_object.hpp>
#include "OutputFileHandler.hpp"

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
class CellDataWriter : public AbstractCellWriter<ELEMENT_DIM, SPACE_DIM>
{
private:

    std::string mOutputDirectory;
    double mStoredFrictionForce;

    friend class boost::serialization::access;
    
    template<class Archive>
    void serialize(Archive& archive, const unsigned int version)
    {
        archive & boost::serialization::base_object<AbstractCellWriter<ELEMENT_DIM, SPACE_DIM> >(*this);
        archive & mOutputDirectory;
        archive & mStoredFrictionForce;
    }
    

public:
    CellDataWriter();
    
    // Override the VisitCell method from the base class
    virtual void VisitCell(CellPtr pCell, AbstractCellPopulation<ELEMENT_DIM, SPACE_DIM>* pCellPopulation) override;
    
    // Method to set the output directory
    void SetOutputDirectory(const std::string& rOutputDirectory)
    {
        mOutputDirectory = rOutputDirectory;
    }
    
    // Method to get the output directory
    std::string GetOutputDirectory() const
    {
        return mOutputDirectory;
    }

    void SetStoredFrictionForce(double storedFrictionForce)
    {
        mStoredFrictionForce = storedFrictionForce;
    }
};

#include "SerializationExportWrapper.hpp"
EXPORT_TEMPLATE_CLASS_ALL_DIMS(CellDataWriter)

#endif // CELL_DATA_WRITER_HPP_
