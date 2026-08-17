clc; clear all; close all;

tspan = [0 10];
x0 = [0;0];


[t,x] = ode45(@motor_1,tspan,x0);

des_theta = 120*pi/180;
err = des_theta-x(1);

theta = x(:,1);
omega = x(:,2);

figure;
plot(t,theta,'b','Linewidth',2)
hold on
plot(t,des_theta,'r','Linewidth',2)
grid on
legend('theta','input voltage')



