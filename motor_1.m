function dx = motor_1(t,x);
  Km = 0.0346;
  Kb = 0.0346;
  R  = 5.78;
  Bm = 0.001;
  J  = 0.001;

  kp = 40;
  kd = 3;

  Beq = Bm + (Kb*Km)/R;
  Keq = Km/R;
  tau_c = 0.001;

  des_theta = 120*pi/180;
  err = des_theta-x(1);

  V = kp*err - kd*x(2);

  Tc = tau_c*sign(x(2));
  dx(1) = x(2);
  dx(2) = (Keq*V - Tc - Beq*x(2))/J;


  end
