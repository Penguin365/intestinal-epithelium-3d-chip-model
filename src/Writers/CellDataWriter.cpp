/*
 * Created by Yue Wang
 */

#include "CellDataWriter.hpp"
#include "AbstractCellPopulation.hpp"
#include "NodeBasedCellPopulation.hpp"
#include "SimulationTime.hpp"
#include "OutputFileHandler.hpp"

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
CellDataWriter<ELEMENT_DIM, SPACE_DIM>::CellDataWriter()
    : AbstractCellWriter<ELEMENT_DIM, SPACE_DIM>("cell_data"),
      mOutputDirectory("")
{
    this->mVtkCellDataName = "CellData";
    this->mOutputScalarData = false;
    this->mOutputVectorData = true;

    // Set up output handler ONCE here and clear previous files
    OutputFileHandler handler("cell_data", true);
}

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
void CellDataWriter<ELEMENT_DIM, SPACE_DIM>::VisitCell(
    CellPtr pCell, AbstractCellPopulation<ELEMENT_DIM, SPACE_DIM>* pCellPopulation)
{
    // Time step
    unsigned time_step = SimulationTime::Instance()->GetTimeStepsElapsed();

    // Node index and position
    unsigned node_index = pCellPopulation->GetLocationIndexUsingCell(pCell);
    c_vector<double, SPACE_DIM> position = pCellPopulation->GetLocationOfCellCentre(pCell);

    // Cell age and birth time
    double cell_age = pCell->GetAge();
    double birth_time = pCell->GetBirthTime();

    // Boundary friction force
    //double boundary_friction = pCell->GetCellData()->GetItem("BoundaryFrictionForce");
    double boundary_friction_x = pCell->GetCellData()->GetItem("BoundaryFrictionForceX");
    double boundary_friction_y = pCell->GetCellData()->GetItem("BoundaryFrictionForceY");
    double boundary_friction_z = pCell->GetCellData()->GetItem("BoundaryFrictionForceZ");

    // Epithelial polarisation force
    double epithelial_polarisation_force_x = pCell->GetCellData()->GetItem("EpithelialPolarisationForceX");
    double epithelial_polarisation_force_y = pCell->GetCellData()->GetItem("EpithelialPolarisationForceY");
    double epithelial_polarisation_force_z = pCell->GetCellData()->GetItem("EpithelialPolarisationForceZ");
    double epithelial_polarisation_force_magnitude = pCell->GetCellData()->GetItem("EpithelialPolarisationForceMagnitude");
    
    // Epithelial spring force
    double epithelial_spring_force_x = pCell->GetCellData()->GetItem("EpithelialSpringForceX");
    double epithelial_spring_force_y = pCell->GetCellData()->GetItem("EpithelialSpringForceY");
    double epithelial_spring_force_z = pCell->GetCellData()->GetItem("EpithelialSpringForceZ");
    double epithelial_spring_force_magnitude = pCell->GetCellData()->GetItem("EpithelialSpringForceMagnitude");

    // Get proliferative type colour (integer)
    unsigned prolif_type = pCell->GetCellProliferativeType()->GetColour();

    
    // Create the "cellData" directory inside the output directory
    std::string cell_data_dir = mOutputDirectory + "/cellData";
    // Create an OutputFileHandler with the correct path
    OutputFileHandler output_file_handler_cell_data(cell_data_dir, false);

    // Define filename dynamically
    std::stringstream filename;
    filename << "cell_data_time_" << time_step << ".dat";

    // Open file in append mode
    out_stream cell_data_file = output_file_handler_cell_data.OpenOutputFile(filename.str(), std::ios::app);
    //out_stream cell_data_file = output_file_handler_cell_data.OpenOutputFile(filename.str());

    // Write data
        // Time, node index, position x, position y, position z, cell age, birth time, boundary friction, 
        // epithelial polarisation force x, epithelial polarisation force y, epithelial polarisation force z, 
        // epithelial polarisation force magnitude
    *cell_data_file << SimulationTime::Instance()->GetTime() << "\t"
                   << node_index << "\t";
    
    for (unsigned i = 0; i < SPACE_DIM; i++)
    {
        *cell_data_file << position[i] << "\t";
    }

    *cell_data_file << cell_age << "\t"
                    << birth_time << "\t"
                    //<< boundary_friction << "\t"
                    << boundary_friction_x << "\t"
                    << boundary_friction_y << "\t"
                    << boundary_friction_z << "\t"
                    << epithelial_polarisation_force_x << "\t"
                    << epithelial_polarisation_force_y << "\t"
                    << epithelial_polarisation_force_z << "\t"
                    << epithelial_polarisation_force_magnitude << "\t"
                    << epithelial_spring_force_x << "\t"
                    << epithelial_spring_force_y << "\t"
                    << epithelial_spring_force_z << "\t"
                    << epithelial_spring_force_magnitude << "\t"
                    << prolif_type << "\n";

    cell_data_file->close();
}

// Explicit template instantiation
template class CellDataWriter<1,1>;
template class CellDataWriter<2,2>;
template class CellDataWriter<3,3>;

#include "SerializationExportWrapperForCpp.hpp"
EXPORT_TEMPLATE_CLASS_ALL_DIMS(CellDataWriter)
