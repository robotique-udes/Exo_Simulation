/**
 * @file BioGeniusController.cpp
 * @brief Definition of the BioGeniusController class
 *
 * @author Samuel Savaria
 * @date 2026-12-13
*/
#include "BioGeniusController.hpp"

BioGeniusController::BioGeniusController(Solution* p_solution) : m_solution(p_solution) {}

void BioGeniusController::computeControls(const SimTK::State& p_state, SimTK::Vector& p_controls) const
{
	if (!m_solution) return; // Early return if no Solution was specified

	// Call the solution to get the desired torque
	double time = p_state.getTime();
	std::array<float, 4> torques = m_solution->getTorque(time);
	SimTK::Vector motorControl(1, 0.0);

	// Apply the desired torque to each motor
	const OpenSim::Socket<OpenSim::Actuator>& socket = getSocket<OpenSim::Actuator>("actuators");
	for (std::size_t i = 0; i < socket.getNumConnectees(); ++i)
	{
		const OpenSim::Actuator* connectee = &socket.getConnectee(i);
		if (connectee->getName() == "exo_knee_motor_l")
		{
			motorControl[0] = torques[0];
			auto motor = dynamic_cast<const OpenSim::CoordinateActuator*>(connectee);
			motor->addInControls(motorControl, p_controls);
		}
		else if (connectee->getName() == "exo_knee_motor_r")
		{
			motorControl[0] = torques[1];
			auto motor = dynamic_cast<const OpenSim::CoordinateActuator*>(connectee);
			motor->addInControls(motorControl, p_controls);
		}
		else if (connectee->getName() == "exo_hip_motor_l")
		{
			motorControl[0] = torques[2];
			auto motor = dynamic_cast<const OpenSim::CoordinateActuator*>(connectee);
			motor->addInControls(motorControl, p_controls);
		}
		else if (connectee->getName() == "exo_hip_motor_r")
		{
			motorControl[0] = torques[3];
			auto motor = dynamic_cast<const OpenSim::CoordinateActuator*>(connectee);
			motor->addInControls(motorControl, p_controls);
		}
	}
}