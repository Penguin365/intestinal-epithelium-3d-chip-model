/*
 * Created by Yue Wang
 */

#include "BoundaryFrictionWriter.hpp"
#include "NodeBasedCellPopulation.hpp"
#include "UblasVectorInclude.hpp"
#include "UblasCustomFunctions.hpp"

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
BoundaryFrictionWriter<ELEMENT_DIM, SPACE_DIM>::BoundaryFrictionWriter()
    : AbstractCellWriter<ELEMENT_DIM, SPACE_DIM>("boundaryfrictionforce.dat")
{
    this->mVtkVectorCellDataName = "BoundaryFrictionForce";
    this->mOutputScalarData = false;
    this->mOutputVectorData = true;
}

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
c_vector<double, SPACE_DIM> BoundaryFrictionWriter<ELEMENT_DIM, SPACE_DIM>::GetVectorCellDataForVtkOutput(
    CellPtr pCell, AbstractCellPopulation<ELEMENT_DIM, SPACE_DIM>* pCellPopulation)
{

    c_vector<double, SPACE_DIM> friction_force = scalar_vector<double>(SPACE_DIM, DOUBLE_UNSET);

    if (dynamic_cast<NodeBasedCellPopulation<SPACE_DIM>*>(pCellPopulation))
    {
        unsigned node_index = pCellPopulation->GetLocationIndexUsingCell(pCell);

        Node<SPACE_DIM>* p_node_i = pCellPopulation->GetNode(node_index);

        const c_vector<double, 3>& r_node_i_location = p_node_i->rGetLocation();

        // Why I need to set all three using get cell data?
        double Xx = pCell->GetCellData()->GetItem("BoundaryFrictionForceX");
        double Xy = pCell->GetCellData()->GetItem("BoundaryFrictionForceY");
        double Xz = pCell->GetCellData()->GetItem("BoundaryFrictionForceZ");

        friction_force = Create_c_vector(Xx,Xy,Xz);
    }

    return friction_force;
}

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
void BoundaryFrictionWriter<ELEMENT_DIM, SPACE_DIM>::VisitCell(
    CellPtr pCell, AbstractCellPopulation<ELEMENT_DIM, SPACE_DIM>* pCellPopulation)
{
    unsigned location_index = pCellPopulation->GetLocationIndexUsingCell(pCell);
    unsigned cell_id = pCell->GetCellId();
    c_vector<double, SPACE_DIM> cell_location = pCellPopulation->GetLocationOfCellCentre(pCell);
    c_vector<double, SPACE_DIM> friction_force = GetVectorCellDataForVtkOutput(pCell, pCellPopulation);

    *this->mpOutStream << location_index << " " << cell_id << " ";
    for (unsigned i=0; i<SPACE_DIM; i++)
    {
        *this->mpOutStream << cell_location[i] << " ";
    }
    for (unsigned i=0; i<SPACE_DIM; i++)
    {
        *this->mpOutStream << friction_force[i] << " ";
    }
}

// Explicit template instantiation
template class BoundaryFrictionWriter<1,1>;
template class BoundaryFrictionWriter<1,2>;
template class BoundaryFrictionWriter<2,2>;
template class BoundaryFrictionWriter<1,3>;
template class BoundaryFrictionWriter<2,3>;
template class BoundaryFrictionWriter<3,3>;

#include "SerializationExportWrapperForCpp.hpp"
EXPORT_TEMPLATE_CLASS_ALL_DIMS(BoundaryFrictionWriter)