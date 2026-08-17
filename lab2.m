clear all;
close all;
clc;

function dx = motor_PD(~,x,Kp,Kd,theta_des)
global Km R Jeq Beq m g a r tau_f_mag
theta = x(1); omega = x(2);

e = theta_des - theta;
u = Kp*e - Kd*omega;

tau_f = -tau_f_mag*sign(omega+1e-6);

theta_dd = (Km*u/R ...
           - Beq*omega ...
           - (m*g*a/r)*sin(theta/r) ...
           + tau_f)/Jeq;

dx = [omega; theta_dd];
end

function dx = motor_PID(~,x,Kp,Kd,Ki,theta_des)
global Km R Jeq Beq m g a r tau_f_mag
theta = x(1); omega = x(2); ei = x(3);

e = theta_des - theta;
u = Kp*e - Kd*omega + Ki*ei;

tau_f = -tau_f_mag*sign(omega+1e-6);

theta_dd = (Km*u/R ...
           - Beq*omega ...
           - (m*g*a/r)*sin(theta/r) ...
           + tau_f)/Jeq;

dx = [omega; theta_dd; e];
end

function dx = motor_openloop(~,x,V)
global Km R Jeq Beq tau_f_mag
omega = x(2);

tau_f = -tau_f_mag*sign(omega+1e-6);

theta_dd = (Km*V/R - Beq*omega + tau_f)/Jeq;

dx = [omega; theta_dd];
end


%% ------------------ PARAMETERS ------------------
global Km Kb R Jeq Bm Beq m g a r tau_f_mag

Km = 0.0346;
Kb = 0.0346;
R  = 5.78;

Jeq = 1e-4;
Bm  = 0.001;
Beq = Bm + (Km*Kb)/R;

m = 0.2;
g = 9.81;
a = 0.1;
r = 3;

tau_f_mag = 0.001;   % Coulomb friction magnitude

theta_des = 90*pi/180;   % desired angle (rad)

opts = odeset('RelTol',1e-6,'AbsTol',1e-8);
tspan = 0:0.001:10;

%% ================= PART 1: PD =================
Kp = 2;
Kd = 0.1;

x0 = [0; 0];

[t,x] = ode45(@(t,x) motor_PD(t,x,Kp,Kd,theta_des),tspan,x0,opts);

theta_deg = x(:,1)*180/pi;

figure;
plot(t,theta_deg,'b','LineWidth',1.5); hold on;
yline(90,'r--');
title('PD Control with Gravity');
xlabel('Time (s)'); ylabel('Angle (deg)');
grid on;

%% ================= PART 2: PID =================
Ki = 5;
x0 = [0; 0; 0];

[t,x] = ode45(@(t,x) motor_PID(t,x,Kp,Kd,Ki,theta_des),tspan,x0,opts);

theta_deg = x(:,1)*180/pi;

figure;
plot(t,theta_deg,'b','LineWidth',1.5); hold on;
yline(90,'r--');
title('PID Control with Gravity');
xlabel('Time (s)'); ylabel('Angle (deg)');
grid on;

%% ================= RISE TIME & OVERSHOOT =================
theta_ss = theta_deg(end);
idx = find(theta_deg >= 0.9*theta_ss,1);
rise_time = t(idx);
overshoot = max(0,(max(theta_deg)-theta_ss)/theta_ss*100);

fprintf('90%% Rise Time = %.4f s\n',rise_time);
fprintf('Overshoot = %.2f %%\n',overshoot);

%% ================= IDENTIFICATION Beq & tau_f =================
a = 0;   % remove gravity

voltages = 1:10;
omega_ss = zeros(length(voltages),1);

for i = 1:length(voltages)
    V = voltages(i);
    [t,x] = ode45(@(t,x) motor_openloop(t,x,V),[0 5],[0;0],opts);
    omega_ss(i) = x(end,2);
end

p = polyfit(omega_ss,voltages',1);

Beq_est   = p(1)*Km/R;
tau_f_est = p(2)*Km/R;

fprintf('\nEstimated Beq = %.6f\n',Beq_est);
fprintf('Actual Beq = %.6f\n',Beq);
fprintf('Estimated Tau_f = %.6f\n',tau_f_est);
fprintf('Actual Tau_f = %.6f\n',tau_f_mag);

figure;
plot(omega_ss,voltages,'bo'); hold on;
plot(omega_ss,polyval(p,omega_ss),'r','LineWidth',1.5);
xlabel('\omega (rad/s)'); ylabel('Voltage (V)');
title('Voltage vs Speed');
grid on;

%% ================= IDENTIFICATION Jeq =================
tau_vals = zeros(length(voltages),1);

for i = 1:length(voltages)
    V = voltages(i);
    [t,x] = ode45(@(t,x) motor_openloop(t,x,V),tspan,[0;0],opts);
    w = x(:,2);
    wss = w(end);
    idx = find(w >= 0.632*wss,1);
    tau_vals(i) = t(idx);
end

Jeq_est = mean(tau_vals)*Beq;

fprintf('\nEstimated Jeq = %.6e\n',Jeq_est);
fprintf('Actual Jeq = %.6e\n',Jeq);

%% ================= FUNCTIONS =================

