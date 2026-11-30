Read only after you tried for 10 minutes.

# Hint 2: the approach

The four TODO steps, with the WPILib classes to look up (they live in the `wpi::math` namespace):

1. Feedforward: build a `wpi::math::ArmFeedforward` from the four feedforward constants (kKs, kKg, kKv, kKa). It answers "how many volts does this motion need if the model were perfect?" Its gravity term is kG times the cosine of the angle, and the angle must be in radians. The constructor takes typed values, not plain doubles. `wpi::units::volt_t{kKs}` makes a voltage from a double; for kV and kA look at the `kv_unit` and `ka_unit` names inside the class, for example `wpi::units::unit_t<wpi::math::ArmFeedforward::kv_unit>{kKv}`.
2. Feedback: build a `wpi::math::ProfiledPIDController<wpi::units::radians>` from kKp, kKi and kKd. Its last argument is a `wpi::math::TrapezoidProfile<wpi::units::radians>::Constraints` made from the maximum velocity and maximum acceleration constants (`wpi::units::radians_per_second_t{...}` for the speed; for the acceleration look at the `Acceleration_t` name inside `wpi::math::ProfiledPIDController<wpi::units::radians>`). The profile turns a far-away goal into a smooth path.
3. Legal range: clamp the goal between kMinGoal and kMaxGoal (`std::clamp`) before you give it to the controller. The legal range has a lower end and an upper end, and both matter.
4. Output: set the goal on the controller (`SetGoal`), ask it for its output with the encoder angle (`Calculate`), and ask the feedforward for its volts using the angle and the velocity of the controller's current profile setpoint (`GetSetpoint().position` and `GetSetpoint().velocity`). Add the two and send the sum with `motor_.SetVoltage(...)`.

About `wpi::units`: WPILib C++ numbers carry their unit in the type, so you cannot pass radians where seconds are expected. `wpi::units::radian_t{x}` wraps a double `x`, and `.value()` gives the plain double back. The encoder's `GetDistance()` returns a plain double in radians (you set that with `SetDistancePerPulse`), so wrap it with `wpi::units::radian_t{...}` before giving it to the controller.

The profile setpoint is where the profile wants the arm to be right now. Use its position and velocity for the feedforward, so the gravity term follows the path.

After this works, tune kKp, kKd and the profile limits and watch the score table.
