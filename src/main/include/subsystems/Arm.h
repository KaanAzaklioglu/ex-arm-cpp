// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "Constants.h"
#include "wpi/drivers/motor/PWMSparkMax.hpp"
#include "wpi/hardware/rotation/Encoder.hpp"

// Arm subsystem. Your job: fill in the four TODO markers (two here, two in Arm.cpp) so the arm reaches a goal angle
// and holds it. Angles are in radians: 0 is horizontal and a positive angle raises the arm. Gravity pulls hardest
// when the arm is horizontal and not at all when it points straight up, so the holding voltage changes with the
// angle. Run ./gradlew test for a quick check, ./gradlew grade for a score.
class Arm {
 public:
  Arm();

  // Run the control loop for one 20 ms step: move toward the goal and hold it there. The grader calls this every
  // step with the current goal, in radians (0 is horizontal, positive raises the arm).
  void ReachGoal(double goalRad);

 private:
  // TODO(1) Build a wpi::math::ArmFeedforward from the four feedforward constants in Constants.h
  //         (kKs, kKg, kKv, kKa) and keep it as a member here. Include its header from wpi/math/controller/.

  // TODO(2) Build a wpi::math::ProfiledPIDController<wpi::units::radians> from kKp, kKi and kKd, with
  //         wpi::math::TrapezoidProfile<wpi::units::radians>::Constraints made from kMaxVelocity and
  //         kMaxAcceleration, and keep it as a member here.

  // Hardware lives in members: the destructor of each one frees its port when the Arm is destroyed (nothing for you
  // to write). Order matters only for readability.
  wpi::Encoder encoder_{constants::kEncoderAChannel, constants::kEncoderBChannel};
  wpi::PWMSparkMax motor_{constants::kMotorPort};
};
