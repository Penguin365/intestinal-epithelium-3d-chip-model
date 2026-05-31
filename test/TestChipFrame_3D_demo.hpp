/*
 * 3D chip-inspired intestinal epithelial model demo.
 *
 * This demo builds on an initial CHASTE project framework developed by
 * Axel A. Almet, with later modifications by Sandra Montes-Olivas.
 *
 * The current model was substantially redeveloped by Yue Wang to simulate
 * 3D intestinal epithelial organisation in a chip-inspired domain, including
 * the model-specific rules, and simulation setup.
 */

#ifndef TEST_CHIP_FRAME_3D_DEMO_HPP_
#define TEST_CHIP_FRAME_3D_DEMO_HPP_

#include <cxxtest/TestSuite.h>

#include <cmath>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#include "AbstractCellBasedTestSuite.hpp"
#include "CellAgesWriter.hpp"
#include "CellBasedSimulationArchiver.hpp"
#include "CellIdWriter.hpp"
#include "CellLabelWriter.hpp"
#include "CellMutationStatesCountWriter.hpp"
#include "CellProliferativePhasesCountWriter.hpp"
#include "CellProliferativeTypesCountWriter.hpp"
#include "CellProliferativeTypesWriter.hpp"
#include "CheckpointArchiveTypes.hpp"
#include "DifferentiatedCellProliferativeType.hpp"
#include "FakePetscSetup.hpp"
#include "NodesOnlyMesh.hpp"
#include "NodeBasedCellPopulation.hpp"
#include "OffLatticeSimulation.hpp"
#include "PetscSetupAndFinalize.hpp"
#include "PlaneBasedCellKiller.hpp"
#include "PlaneBoundaryCondition.hpp"
#include "SmartPointers.hpp"
#include "TransitCellProliferativeType.hpp"
#include "WildTypeCellMutationState.hpp"

#include "BoundaryFrictionWriter.hpp"
#include "CellDataWriter.hpp"
#include "CellPolarityWriter.hpp"
#include "ChipBoundaryFrictionForce.hpp"
#include "EpithelialLayerLinearSpringForceYue.hpp"
#include "EpithelialLayerPolarisationForceYue.hpp"
#include "EpithelialSpringForceWriter.hpp"
#include "ForcesTrackingModifier.hpp"
#include "HardCellMutationState.hpp"
#include "HeightDependentNeighbourContactInhibitionCellCycleModel.hpp"
#include "HeightTrackingModifier.hpp"
#include "NeighbourNumberTrackingModifier.hpp"
#include "NetForceWriter.hpp"
#include "PolarisationForceWriter.hpp"
#include "PolarisationTrackingModifier_bending.hpp"
 
 // Measurement: cell colored with same ancestor (how different part of tissue was created, daughter cell inherited mother cells' color)
 //1. division rule
 //2. increase the force (spring force)/interaction radius (node based population) between cells
 //3. max height of all cells//neighbours (crowd, decrease proliferaive rate)
class TestChipFrame_3D_demo : public AbstractCellBasedTestSuite
 {
 public:
   void Test3DChipModelDemo()
     {
         EXIT_IF_PARALLEL;

         RandomNumberGenerator::Instance()->Reseed(time(nullptr));
         // Parameters for the simulation end time and timesteps
         double dt = 0.01; //0.01
         // double sampling_timestep = 0.5/dt;
         // double end_time = 168; // 7 days
 
         // Define parameter sweep ranges
         //unsigned neighbourThresholds[] = {8, 9, 10}; // Neighborhood threshold values
         //unsigned neighbourThresholdsCI[] = {6, 7, 8}; // Contact inhibition threshold values
         double stiffnessRatios[] = {4, 4.25, 4.5, 4.75, 5}; // Stiffness ratios
         //double targetProportions[] = {0.8, 0.9, 1.0}; // Target proportions
         //double interactionRadii[] = {1.25, 1.5}; // Interaction radii
         //double globalInteractionRadii[] = {1.25, 1.5}; // Global interaction radii

         // Parameters for the simulation sweep
         double target_proportion = 0.7;//0.97;
         //double stiffness_ratio_paneth = 1;
         //unsigned numberOfNeighboursThreshold = 10;
         unsigned numberOfNeighboursCI = 6;

         // Interaction radius
          double globalInteractionRadius = 1.35;
        //  double interactionRadius = globalInteractionRadius;
        //  double cut_off_length = globalInteractionRadius;
        //  double neighbourDetectRadius = globalInteractionRadius;
         //double height_threshold = 5.0;
 
         // Parameters for the spring forces
         double epithelial_epithelial_stiffness = 0.8;//1.0;
         double epithelial_nonepithelial_stiffness = 0.0;
         double nonepithelial_nonepithelial_stiffness = 0.0;
         
         // Parameters for the mesh
         double length_of_box = 20.0; //x
         double height_of_box = 15.0; //y
         double width_of_box = 10.0; //z
         unsigned cells_across_x = 20;
         unsigned cells_across_y = 15;
         unsigned cells_across_z = 10;
         double scaling_x = length_of_box / (double(cells_across_x - 1));
         double scaling_y = height_of_box / (double(cells_across_y - 1));
         double scaling_z = width_of_box / (double(cells_across_z - 1));
 
         // Parameters for seeding
         bool use_random_init = true;
         double num_seed_cells = 30;

 
         // Create a 3D NodeBasedCellPopulation consisting of cells evenly spaced in a regular grid
         // Loop through all combinations of parameters
 
         // neighbour threshold
         // stiffness ratio
         // target proportion
         // interaction radius
 
          //for (unsigned n = 0; n < sizeof(neighbourThresholds) / sizeof(neighbourThresholds[0]); n++)
          //{
                //unsigned numberOfNeighboursThreshold = neighbourThresholds[n];
 
               for (unsigned s = 0; s < sizeof(stiffnessRatios) / sizeof(stiffnessRatios[0]); s++)
               {
                  double stiffness_ratio_paneth = stiffnessRatios[s];
 
              //     for (unsigned t = 0; t < sizeof(targetProportions) / sizeof(targetProportions[0]); t++)
              //     {
              //         double target_proportion = targetProportions[t];
             // for (unsigned i = 0; i < sizeof(interactionRadii) / sizeof(interactionRadii[0]); i++)
             // {
             //   double interactionRadius = interactionRadii[i];
               
                // for (unsigned j = 0; j < sizeof(neighbourThresholdsCI) / sizeof(neighbourThresholdsCI[0]); j++)
                // {
                //   unsigned numberOfNeighboursCI = neighbourThresholdsCI[j];
                  
                  // for (unsigned k = 0; k < sizeof(globalInteractionRadii) / sizeof(globalInteractionRadii[0]); k++)
                  // {
                  //     double globalInteractionRadius = globalInteractionRadii[k];
 


         double interactionRadius = globalInteractionRadius;
         double cut_off_length = globalInteractionRadius;
         double neighbourDetectRadius = globalInteractionRadius;
      try{
      std::vector<Node<3>*> nodes;
      if (use_random_init)
      {
          for (unsigned i = 0; i < num_seed_cells; ++i)
          {
              double x = length_of_box * RandomNumberGenerator::Instance()->ranf();
              double y = 0.0;
              double z = width_of_box * RandomNumberGenerator::Instance()->ranf();

              nodes.push_back(new Node<3>(i, false, x, y, z));
          }
      }
      else
      {
        unsigned index = 0;
        for (unsigned i = 0; i < cells_across_x; i++)
        {
            for (unsigned j = 0; j < 1; j++)
            {
                for (unsigned k = 0; k < cells_across_z; k++)
                {
                    nodes.push_back(new Node<3>(index, false, (double) i * scaling_x, (double) j * scaling_y, (double) k * scaling_z));
                    index++;
                }
            }
        }
      }
 
         // Create and configure the mesh
         NodesOnlyMesh<3> mesh;
         mesh.ConstructNodesWithoutMesh(nodes, interactionRadius);
 
         // Create cells and assign them to the nodes
         std::vector<CellPtr> cells;
         boost::shared_ptr<AbstractCellProperty> p_soft_type = CellPropertyRegistry::Instance()->Get<TransitCellProliferativeType>();
         boost::shared_ptr<AbstractCellProperty> p_hard_state = CellPropertyRegistry::Instance()->Get<HardCellMutationState>();
         boost::shared_ptr<AbstractCellProperty> p_wildtype_state = CellPropertyRegistry::Instance()->Get<WildTypeCellMutationState>();
         boost::shared_ptr<AbstractCellProperty> p_diff_type = CellPropertyRegistry::Instance()->Get<DifferentiatedCellProliferativeType>();

         
         // Use the node based neighbour contact inhibition cell cycle model
         for (unsigned i = 0; i < mesh.GetNumNodes(); ++i)
         {
             //MAKE_PTR(NodeBasedNeighbourContactInhibitionCellCycleModel, p_cycle_model);
             HeightDependentNeighbourContactInhibitionCellCycleModel* p_cycle_model = new HeightDependentNeighbourContactInhibitionCellCycleModel();
             p_cycle_model->SetNeighbourThreshold(numberOfNeighboursCI);
             p_cycle_model->SetTargetProportion(target_proportion);
             //p_cycle_model->SetBirthTime(-2.0 * (double)i);
             double birth_time = 12.0*RandomNumberGenerator::Instance()->ranf();
             p_cycle_model->SetBirthTime(-birth_time);
 
             CellPtr p_cell(new Cell(p_wildtype_state, p_cycle_model));
             p_cell->SetCellProliferativeType(p_soft_type);
             p_cell->InitialiseCellCycleModel();
 
             cells.push_back(p_cell);
         }
 
 
         // Create the cell population
         NodeBasedCellPopulation<3> node_based_cell_population(mesh, cells);
         node_based_cell_population.AddCellPopulationCountWriter<CellProliferativeTypesCountWriter>();
         node_based_cell_population.AddCellPopulationCountWriter<CellMutationStatesCountWriter>();
         node_based_cell_population.AddCellWriter<CellAgesWriter>();
         node_based_cell_population.AddCellPopulationCountWriter<CellProliferativePhasesCountWriter>();
         node_based_cell_population.AddCellWriter<CellIdWriter>();
         node_based_cell_population.AddCellWriter<CellLabelWriter>();
 
         for (auto i=0; i<nodes.size(); i++){
              CellPtr p_cell_ib = node_based_cell_population.GetCellUsingLocationIndex(i);
 
              //Randomly generate number
              double random_number = RandomNumberGenerator::Instance()->ranf();
 
             if(random_number > target_proportion)
             {
               p_cell_ib->SetMutationState(p_hard_state);
               p_cell_ib->SetCellProliferativeType(p_diff_type);
             }
             else
             {
               p_cell_ib->SetCellProliferativeType(p_soft_type);
             }
 
              c_vector<double, 3> cell_location = node_based_cell_population.GetLocationOfCellCentre(p_cell_ib);
 
             double dist = norm_2(cell_location);
 
             double init_Theta = acosf(0.0); 
             double init_Phi = atan2(1,0);
                 
             p_cell_ib->GetCellData()->SetItem("Theta",init_Theta);
             p_cell_ib->GetCellData()->SetItem("Phi",init_Phi);
          }
 
         node_based_cell_population.AddCellWriter<CellPolarityWriter>();
 
         // boost::shared_ptr<AbstractCentreBasedDivisionRule<3, 3>> p_division_rule(
         //     new PlaneRandomDirectionCentreBasedDivisionRule<3, 3>());
         // node_based_cell_population.SetCentreBasedDivisionRule(p_division_rule);
 
         // Set up cell-based simulation
         OffLatticeSimulation<3> simulator(node_based_cell_population);
 
 
         // Create output directory string
         std::stringstream output_dir;
        output_dir << "ChipFrame3D_demo/"
            //<< "NKill_" << numberOfNeighboursThreshold
            << "NCI_" << numberOfNeighboursCI
            << "_SR_" << stiffness_ratio_paneth
            << "_TP_" << target_proportion
            //<< "_IR_" << interactionRadius
            //<< "_COff_" << cut_off_length
            << "_GlobalIR_" << globalInteractionRadius;
 
         // Convert to string
         std::string output_directory = output_dir.str();
 
         // Set output directory in simulator
         simulator.SetOutputDirectory(output_directory);
 
         //simulator.SetOutputDirectory("3D_NodeBasedBox");
         simulator.SetSamplingTimestepMultiple(50);
         simulator.SetDt(dt);
         simulator.SetEndTime(192.0);
 
         MAKE_PTR(ForcesTrackingModifier<3>, p_forces_modifier);
         simulator.AddSimulationModifier(p_forces_modifier);
 
         MAKE_PTR(NeighbourNumberTrackingModifier<3>, p_neigh_modifier);
         p_neigh_modifier->SetInteractionRadius(neighbourDetectRadius);
         simulator.AddSimulationModifier(p_neigh_modifier);
 
         MAKE_PTR(EpithelialLayerPolarisationForceYue<3>, p_pol);
         simulator.AddForce(p_pol);
 
         MAKE_PTR(EpithelialLayerLinearSpringForceYue<3>, p_spring_force);
         p_spring_force->SetCutOffLength(cut_off_length);
 
         //Set the spring stiffnesses
         p_spring_force->SetEpithelialEpithelialSpringStiffness(epithelial_epithelial_stiffness);
         p_spring_force->SetEpithelialNonepithelialSpringStiffness(epithelial_nonepithelial_stiffness);
         p_spring_force->SetNonepithelialNonepithelialSpringStiffness(nonepithelial_nonepithelial_stiffness);
         p_spring_force->SetHardCellStiffnessRatio(stiffness_ratio_paneth);
         simulator.AddForce(p_spring_force);
 
 
         MAKE_PTR(ChipBoundaryFrictionForce<3>, p_chip_boundary_friction_force);
         p_chip_boundary_friction_force->SetBoundaryThreshold(0.5);
         p_chip_boundary_friction_force->SetFrictionCoefficient(1.0);
         p_chip_boundary_friction_force->SetXMax(length_of_box);
         p_chip_boundary_friction_force->SetYMax(height_of_box);
         p_chip_boundary_friction_force->SetZMax(width_of_box);
 
         simulator.AddForce(p_chip_boundary_friction_force);
 
         node_based_cell_population.AddCellWriter<BoundaryFrictionWriter>();
         node_based_cell_population.AddCellWriter<PolarisationForceWriter>();
         node_based_cell_population.AddCellWriter<EpithelialSpringForceWriter>();
         node_based_cell_population.AddCellWriter<NetForceWriter>();
         node_based_cell_population.AddCellWriter<CellProliferativeTypesWriter>();
 
         // Create and add CellDataWriter
         boost::shared_ptr<CellDataWriter<3, 3>> p_celldata_writer(new CellDataWriter<3, 3>());
         p_celldata_writer->SetOutputDirectory(output_directory);
         node_based_cell_population.AddCellWriter(p_celldata_writer);
   
         // Create some plane boundary conditions to restrict to box and pass them to the simulation
 
         // Restrict to x>0
         MAKE_PTR_ARGS(PlaneBoundaryCondition<3>, p_boundary_condition_1, (&node_based_cell_population, zero_vector<double>(3), -unit_vector<double>(3,0)));
         simulator.AddCellPopulationBoundaryCondition(p_boundary_condition_1);
 
         //Restric to x < length_of_box
         MAKE_PTR_ARGS(PlaneBoundaryCondition<3>, p_boundary_condition_2, (&node_based_cell_population, length_of_box*unit_vector<double>(3,0), unit_vector<double>(3,0)));
         simulator.AddCellPopulationBoundaryCondition(p_boundary_condition_2);
 
         // Restrict to y>0
         MAKE_PTR_ARGS(PlaneBoundaryCondition<3>, p_boundary_condition_3, (&node_based_cell_population, zero_vector<double>(3), -unit_vector<double>(3,1)));
         simulator.AddCellPopulationBoundaryCondition(p_boundary_condition_3);
 
         // Create cell killer at y= height_of_box
         MAKE_PTR_ARGS(PlaneBasedCellKiller<3>, p_cell_killer,(&node_based_cell_population,  height_of_box*unit_vector<double>(3,1), unit_vector<double>(3,1)));
         simulator.AddCellKiller(p_cell_killer);
 
         // Restrict to z > 0
         MAKE_PTR_ARGS(PlaneBoundaryCondition<3>, p_boundary_condition_5, (&node_based_cell_population, zero_vector<double>(3), -unit_vector<double>(3,2)));
         simulator.AddCellPopulationBoundaryCondition(p_boundary_condition_5);
 
         // Restrict to z < width_of_box
         MAKE_PTR_ARGS(PlaneBoundaryCondition<3>, p_boundary_condition_4, (&node_based_cell_population, width_of_box*unit_vector<double>(3,2), unit_vector<double>(3,2)));
         simulator.AddCellPopulationBoundaryCondition(p_boundary_condition_4);
 
         // Add tracking modifier - we don't have it at this point
         MAKE_PTR(PolarisationTrackingModifier_bending<3>, p_modifier);
         simulator.AddSimulationModifier(p_modifier);
 
         // Add height tracking modifier
         MAKE_PTR(HeightTrackingModifier<3>, p_height_modifier);
         simulator.AddSimulationModifier(p_height_modifier);
 
         //Add a random cell killer to remove cells that are trapped by other cells
        //  MAKE_PTR_ARGS(RandomEpiCellKiller, p_killer, (&node_based_cell_population, numberOfNeighboursThreshold, interactionRadius));
        //  simulator.AddCellKiller(p_killer);
 
         // MAKE_PTR_ARGS(StochasticCellNumberControllingKiller, p_control_killer, (&node_based_cell_population, 900));
         // simulator.AddCellKiller(p_control_killer);
         
 
         // Run simulation
         simulator.Solve();
   
         //Tidying up
       SimulationTime::Instance()->Destroy();
       SimulationTime::Instance()->SetStartTime(0.0);
        }
        catch (const std::exception& e)
        {
            std::cerr << "[WARN] Simulation failed for combo: "
                      << "NCI=" << numberOfNeighboursCI
                      << ", SR=" << stiffness_ratio_paneth
                      << ", TP=" << target_proportion
                      << ", globalIR=" << globalInteractionRadius
                      << " -- " << e.what() << std::endl;

            std::ofstream fail_log("chipframe3d_demo_failed_combos.csv", std::ios::app);
            fail_log << "NCI=" << numberOfNeighboursCI
                     << ", SR=" << stiffness_ratio_paneth
                     << ", TP=" << target_proportion
                     << ", globalIR=" << globalInteractionRadius
                     << ",error," << e.what() << "\n";
            fail_log.close();

            SimulationTime::Instance()->Destroy();
            SimulationTime::Instance()->SetStartTime(0.0);

            continue;
        }
        }
        
       //}
      //}
 
  }};

#endif // TEST_CHIP_FRAME_3D_DEMO_HPP_
 