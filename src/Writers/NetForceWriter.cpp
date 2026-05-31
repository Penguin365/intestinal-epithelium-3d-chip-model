/*
 * Created by Yue Wang
 */

#include "NetForceWriter.hpp"
#include "NodeBasedCellPopulation.hpp"
#include "UblasVectorInclude.hpp"
#include "UblasCustomFunctions.hpp"

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
NetForceWriter<ELEMENT_DIM, SPACE_DIM>::NetForceWriter()
    : AbstractCellWriter<ELEMENT_DIM, SPACE_DIM>("netforce.dat")
{
    this->mVtkVectorCellDataName = "NetForce";
    this->mOutputScalarData = false;
    this->mOutputVectorData = true;
}

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
c_vector<double, SPACE_DIM> NetForceWriter<ELEMENT_DIM, SPACE_DIM>::GetVectorCellDataForVtkOutput(
    CellPtr pCell, AbstractCellPopulation<ELEMENT_DIM, SPACE_DIM>* pCellPopulation)
{

    c_vector<double, SPACE_DIM> net_force = scalar_vector<double>(SPACE_DIM, DOUBLE_UNSET);

    if (dynamic_cast<NodeBasedCellPopulation<SPACE_DIM>*>(pCellPopulation))
    {
        unsigned node_index = pCellPopulation->GetLocationIndexUsingCell(pCell);

        Node<SPACE_DIM>* p_node_i = pCellPopulation->GetNode(node_index);

        const c_vector<double, 3>& r_node_i_location = p_node_i->rGetLocation();

        double Xx_net = pCell->GetCellData()->GetItem("BoundaryFrictionForceX")
                        + pCell->GetCellData()->GetItem("EpithelialPolarisationForceX")
                        + pCell->GetCellData()->GetItem("EpithelialSpringForceX");
        double Xy_net = pCell->GetCellData()->GetItem("BoundaryFrictionForceY")
                        + pCell->GetCellData()->GetItem("EpithelialPolarisationForceY")
                        + pCell->GetCellData()->GetItem("EpithelialSpringForceY");
        double Xz_net = pCell->GetCellData()->GetItem("BoundaryFrictionForceZ")
                        + pCell->GetCellData()->GetItem("EpithelialPolarisationForceZ")
                        + pCell->GetCellData()->GetItem("EpithelialSpringForceZ");

        net_force = Create_c_vector(Xx_net,Xy_net,Xz_net);
    }

    return net_force;
}

template<unsigned ELEMENT_DIM, unsigned SPACE_DIM>
void NetForceWriter<ELEMENT_DIM, SPACE_DIM>::VisitCell(
    CellPtr pCell, AbstractCellPopulation<ELEMENT_DIM, SPACE_DIM>* pCellPopulation)
{
    unsigned location_index = pCellPopulation->GetLocationIndexUsingCell(pCell);
    unsigned cell_id = pCell->GetCellId();
    c_vector<double, SPACE_DIM> cell_location = pCellPopulation->GetLocationOfCellCentre(pCell);
    c_vector<double, SPACE_DIM> net_force = GetVectorCellDataForVtkOutput(pCell, pCellPopulation);

    *this->mpOutStream << location_index << " " << cell_id << " ";
    for (unsigned i=0; i<SPACE_DIM; i++)
    {
        *this->mpOutStream << cell_location[i] << " ";
    }
    for (unsigned i=0; i<SPACE_DIM; i++)
    {
        *this->mpOutStream << net_force[i] << " ";
    }
}

// Explicit template instantiation
template class NetForceWriter<1,1>;
template class NetForceWriter<1,2>;
template class NetForceWriter<2,2>;
template class NetForceWriter<1,3>;
template class NetForceWriter<2,3>;
template class NetForceWriter<3,3>;

#include "SerializationExportWrapperForCpp.hpp"
EXPORT_TEMPLATE_CLASS_ALL_DIMS(NetForceWriter)