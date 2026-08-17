x0 = [0; 0];
tspan = [0,10];

function dx = pmdc1(t, x);

J = 0.001;
Km = 0.0346; Kb = 0.0346;
R = 5.78;
Bm = 0.001;
Beq = Bm + (Km*Kb)/R;
tau = 0.001;
v = sin(t);

dx = zeros(2,1);

dx(1) = x(2);
dx(2) = (Km*v/R - tau*sign(x(2)) - Beq*x(2))/J;

end


[t,x] = ode45(@pmdc1, tspan, x0);
V = sin(t);
theta = x(:,1);
omega = x(:,2);

figure;
plot(t, theta, "r", "LineWidth", 2); hold on;
plot(t, V, "b", "LineWidth", 2);
grid on;

xlabel("Time");
ylabel("State");
legend("Position", "Angular Velocity");
title("Task 3");

