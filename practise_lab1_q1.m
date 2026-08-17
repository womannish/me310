clc; clear all; close all;

x = [-10:1:10];
y1 = x.^2;
y2 = cos(x);

figure;
plot(x,y1);
hold on;
plot(x,y2);
grid on;
xlabel('x');
ylabel('y');
legend('y1 = x^2','y2 = cos(x)');
