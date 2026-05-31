/*
 * Created by Yue Wang
 */

#include "HeightDependentNeighbourContactInhibitionCellCycleModel.hpp"
#include "Exception.hpp"
#include "SmartPointers.hpp"
#include "Cell.hpp"
#include "CellLabel.hpp"
#include "DifferentiatedCellProliferativeType.hpp"
#include "RandomNumberGenerator.hpp"
#include "WildTypeCellMutationState.hpp"
#include "HardCellMutationState.hpp"
#include "TransitCellProliferativeType.hpp"
#include "ProliferativeCellColourLabel.hpp"

HeightDependentNeighbourContactInhibitionCellCycleModel::HeightDependentNeighbourContactInhibitionCellCycleModel()
    : AbstractSimplePhaseBasedCellCycleModel(),
      mNeighbourThreshold(6),
      mTargetProportion(DOUBLE_UNSET)
{
}

HeightDependentNeighbourContactInhibitionCellCycleModel::~HeightDependentNeighbourContactInhibitionCellCycleModel()
{
}

void HeightDependentNeighbourContactInhibitionCellCycleModel::SetNeighbourThreshold(unsigned threshold)
{
    mNeighbourThreshold = threshold;
}

unsigned HeightDependentNeighbourContactInhibitionCellCycleModel::GetNeighbourThreshold() const
{
    return mNeighbourThreshold;
}

void HeightDependentNeighbourContactInhibitionCellCycleModel::SetTargetProportion(double targetProportion)
{
    mTargetProportion = targetProportion;
}

double HeightDependentNeighbourContactInhibitionCellCycleModel::GetTargetProportion() const
{
    return mTargetProportion;
}

// void HeightDependentNeighbourContactInhibitionCellCycleModel::SetHeightThreshold(double heightThreshold)
// {
//     mHeightThreshold = heightThreshold;
// }

// double HeightDependentNeighbourContactInhibitionCellCycleModel::GetHeightThreshold() const
// {
//     return mHeightThreshold;
// }

// test height dependent

void HeightDependentNeighbourContactInhibitionCellCycleModel::UpdateCellCyclePhase()
{
    assert(mpCell != nullptr);

    mpCell->RemoveCellProperty<CellLabel>();

    //MAKE_PTR(CellLabel, p_label_g0);

    // if (mpCell->GetMutationState()->IsType<HardCellMutationState>())
    // {
    //     mCurrentCellCyclePhase = G_ZERO_PHASE;
    //     //mpCell->AddCellProperty(p_label_g0);
    //     return;
    // }

    if (mpCell->GetMutationState()->IsType<HardCellMutationState>() ||
        mpCell->GetCellProliferativeType()->IsType<DifferentiatedCellProliferativeType>())
    {
        mCurrentCellCyclePhase = G_ZERO_PHASE;
        return;
    }

    double cell_height = mpCell->GetCellData()->GetItem("height");

    if (cell_height > 3.0)
    {
        mCurrentCellCyclePhase = G_ZERO_PHASE;
        //mpCell->AddCellProperty(p_label_g0);
        return;
    }

    double neighbour_number = mpCell->GetCellData()->GetItem("neighbour_count");

    double current_time = SimulationTime::Instance()->GetTime();

    if (neighbour_number >= mNeighbourThreshold)
    {
        mCurrentCellCyclePhase = G_ZERO_PHASE;
        //mpCell->AddCellProperty(p_label_g0);
    }
    else
    {
        if (mCurrentCellCyclePhase == G_ZERO_PHASE)
        {
            mCurrentCellCyclePhase = G_ONE_PHASE;
            //mpCell->RemoveCellProperty<CellLabel>();
        }
    }

    AbstractSimplePhaseBasedCellCycleModel::UpdateCellCyclePhase();
}


// void HeightDependentNeighbourContactInhibitionCellCycleModel::UpdateCellCyclePhase()
// {
//     assert(mpCell != nullptr);

//     // if (mpCell->HasCellProperty<ProliferativeCellColourLabel>())
//     // {
//     //     mpCell->RemoveCellProperty<ProliferativeCellColourLabel>();
//     // }

//     mpCell->RemoveCellProperty<CellLabel>();

//     // Define labels for different proliferation states
//     MAKE_PTR(CellLabel, p_label_g0);


//     // Only apply contact inhibition to proliferative cells (transit/stem)
//     if (mpCell->GetMutationState()->IsType<HardCellMutationState>())
//     {
//         mCurrentCellCyclePhase = G_ZERO_PHASE;
        
//         mpCell->AddCellProperty(p_label_g0);

//         return;
//     }


//     // Get neighbour number from CellData (set by a modifier)
//     double neighbour_number = mpCell->GetCellData()->GetItem("neighbour_count");

//     // Get the current time
//     double current_time = SimulationTime::Instance()->GetTime();

//     // Apply contact inhibition
//     if (neighbour_number >= mNeighbourThreshold)
//     {
//         mCurrentCellCyclePhase = G_ZERO_PHASE;

//         mpCell->AddCellProperty(p_label_g0);
//     }
//     else
//     {
//         if (mCurrentCellCyclePhase == G_ZERO_PHASE)
//         {   
//             mCurrentCellCyclePhase = G_ONE_PHASE;
//             mpCell->RemoveCellProperty<CellLabel>();
//         }
        
//         // mG1Duration = GetTransitCellG1Duration();

//         // if (current_time > 48.0)
//         // {
//         //     if (neighbour_number <= 1)
//         //     {
//         //         mG1Duration = 1000.0; // Stop proliferation
                 
//         //     }
//         //     else if (neighbour_number <= 4)
//         //     {
//         //         mG1Duration = 3.0 * mG1Duration; // Slowed proliferation
//         //     }
//         // }
//     }

    // Use default phase update logic (G1→S→G2→M)
    //AbstractSimplePhaseBasedCellCycleModel::UpdateCellCyclePhase();
//}

// void HeightDependentNeighbourContactInhibitionCellCycleModel::SetG1Duration()
// {

//     // Get cell height
//     double cell_height = mpCell->GetCellData()->GetItem("height");

// }

void HeightDependentNeighbourContactInhibitionCellCycleModel::InitialiseDaughterCell()
{
    // Set cell proliferative type to Transit
    boost::shared_ptr<AbstractCellProperty> p_transit_type =
        mpCell->rGetCellPropertyCollection().GetCellPropertyRegistry()->Get<TransitCellProliferativeType>();
    mpCell->SetCellProliferativeType(p_transit_type);

    // Randomly assign mutation state: Hard (Paneth) or WildType (Stem)
    double target_proportion = GetTargetProportion();
    double uniform_random = RandomNumberGenerator::Instance()->ranf();

    if (uniform_random < (1 - target_proportion))
    {
        // Becomes Paneth cell
        boost::shared_ptr<AbstractCellProperty> p_hard_state =
            mpCell->rGetCellPropertyCollection().GetCellPropertyRegistry()->Get<HardCellMutationState>();
        mpCell->SetMutationState(p_hard_state);

        boost::shared_ptr<AbstractCellProperty> p_diff_type =
            mpCell->rGetCellPropertyCollection().GetCellPropertyRegistry()->Get<DifferentiatedCellProliferativeType>();
        mpCell->SetCellProliferativeType(p_diff_type);
    }
    else
    {
        // Becomes WildType (stem)
        boost::shared_ptr<AbstractCellProperty> p_wildtype_state =
            mpCell->rGetCellPropertyCollection().GetCellPropertyRegistry()->Get<WildTypeCellMutationState>();
        mpCell->SetMutationState(p_wildtype_state);
    }

    // Call parent method
    AbstractSimplePhaseBasedCellCycleModel::InitialiseDaughterCell();
}


AbstractCellCycleModel* HeightDependentNeighbourContactInhibitionCellCycleModel::CreateCellCycleModel()
{
    //return new HeightDependentNeighbourContactInhibitionCellCycleModel(*this);
    auto* p_model = new HeightDependentNeighbourContactInhibitionCellCycleModel(*this);
    p_model->SetTargetProportion(mTargetProportion);
    p_model->SetNeighbourThreshold(mNeighbourThreshold);
    return p_model;
}

void HeightDependentNeighbourContactInhibitionCellCycleModel::OutputCellCycleModelParameters(out_stream& rParamsFile)
{
    *rParamsFile << "\t<NeighbourThreshold>" << mNeighbourThreshold << "</NeighbourThreshold>\n";
    *rParamsFile << "\t<TargetProportion>" << mTargetProportion << "</TargetProportion>\n";
    AbstractSimplePhaseBasedCellCycleModel::OutputCellCycleModelParameters(rParamsFile);
}

#include "SerializationExportWrapperForCpp.hpp"
CHASTE_CLASS_EXPORT(HeightDependentNeighbourContactInhibitionCellCycleModel)
