/**
 * @file BioGeniusController.hpp
 * @brief Declaration of the BioGeniusController class
 * @details The BioGeniusController calls the Solution at every time step.
 *          It applies the torque returned by the Solution to the motor actuators.
 *
 * @author Samuel Savaria
 * @date 2026-12-13
*/
#ifndef BIOGENIUS_BASE_CONTROLLER_HPP
#define BIOGENIUS_BASE_CONTROLLER_HPP

#include <OpenSim/OpenSim.h>
#include "Solution.hpp"

/**
 * @brief The BioGeniusController calls the Solution at every time step.
 *        It applies the torque returned by the Solution to the motor actuators.
 */
class BioGeniusController : OpenSim::Controller
{
OpenSim_DECLARE_CONCRETE_OBJECT(BioGeniusController, OpenSim::Controller);

public:
	/**
	 * @brief Constructor that takes a Solution
	 * @param solution The Solution to use
	 */
	BioGeniusController(Solution* solution);

	/**
	 * @brief Override of the computeControls virtual function that gets called every time step
	 * @param state    The current state of the stimulation
	 * @param controls The current controls
	 */
	void computeControls(const SimTK::State& state, SimTK::Vector& controls) const override;

private:
	Solution* m_solution = nullptr; //< The solution to call
};

#endif