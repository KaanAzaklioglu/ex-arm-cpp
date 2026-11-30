// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include <numbers>

// Ports, limits and the numbers you tune. The physical arm (gearing, mass, motor) is simulated by the grader, not by
// this project; its data sheet is in README.md. Plain doubles: every angle in this project is in radians, with 0
// pointing horizontally and a positive angle raising the arm. Seconds, volts.
namespace constants {

inline constexpr int kMotorPort = 0;
inline constexpr int kEncoderAChannel = 0;
inline constexpr int kEncoderBChannel = 1;
inline constexpr int kJoystickPort = 0;

// Lowest legal goal, in radians. The hard stop is a little lower; stay above this.
inline constexpr double kMinGoal = -0.20;
// Highest legal goal, in radians. The hard stop is a little higher; stay below this.
inline constexpr double kMaxGoal = 1.85;

// Published feedforward numbers (they match the data sheet in README.md).
inline constexpr double kKs = 0.0;     // volts (V)
inline constexpr double kKg = 0.339;   // volts (V) to hold the arm horizontal; less as it rises
inline constexpr double kKv = 1.984;   // volts per radian per second (V/(rad/s))
inline constexpr double kKa = 0.0115;  // volts per radian per second squared (V/(rad/s^2))

// Numbers you are expected to tune.
inline constexpr double kKp = 6.0;  // volts per radian of error: how hard feedback pushes
inline constexpr double kKi = 0.0;  // volts per radian-second of accumulated error
inline constexpr double kKd = 0.0;  // volts per rad/s of error rate: damps the motion
inline constexpr double kMaxVelocity = 2.0;      // rad/s: top speed of the motion profile
inline constexpr double kMaxAcceleration = 4.0;  // rad/s^2: how quickly the profile speeds up

// Goal used by the scaffolding Robot class when the trigger is held, in radians.
inline constexpr double kSetpoint = 1.20;

inline constexpr int kEncoderPulsesPerRevolution = 4096;

// distance per pulse = (angle per revolution) / (pulses per revolution) = (2 * Pi) / ppr
// The encoder sits on the arm shaft, so one revolution of the encoder is one turn of the arm.
inline constexpr double kEncoderRadPerPulse = 2.0 * std::numbers::pi / kEncoderPulsesPerRevolution;

}  // namespace constants
