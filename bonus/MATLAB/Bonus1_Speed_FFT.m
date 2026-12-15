clc
clear
close all

load('PartA_Speed_HW_20s.mat');

Fs = 100;
N = length(rpmPartA);

Y = fft(rpmPartA - mean(rpmPartA));

P2 = abs(Y/N);
P1 = P2(1:floor(N/2)+1);
P1(2:end) = 2*P1(2:end);

f = Fs*(0:floor(N/2))/N;

figure
plot(f,P1);
xlabel('Frequency (Hz)');
ylabel('Amplitude (RPM)');
title('FFT of Measured Rotor Speed');
grid on;

% Dominant nonzero frequency
[amp,idx] = max(P1(2:end));
dominant_frequency = f(idx+1);
disp(dominant_frequency)
disp(amp)
exportgraphics(gcf,'Bonus1_Speed_FFT.png','Resolution',300);
