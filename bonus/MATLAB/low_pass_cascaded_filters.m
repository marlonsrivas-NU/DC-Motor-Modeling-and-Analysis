clc
clear

load('PartA_speed_HW_20s.mat','rpmPartA','tPartA')

Fs = 100;
N = length(rpmPartA);

Y = fft(rpmPartA);

P2 = abs(Y/N);

% Single-sided spectrum
P1 = P2(1:floor(N/2)+1);
P1(2:end) = 2*P1(2:end);

% Frequency vector
f = Fs*(0:floor(N/2))/N;

figure
plot(f,P1);
xlabel('Frequency (Hz)');
ylabel('Amplitude (RPM)');
grid on;


vin = 5 * (rpmPartA);
input_signal = timeseries(vin,tPartA);


figure
plot(tPartA,rpmPartA);
xlabel('time');
ylabel('RPM');
grid on;
hold on;


out = sim("test_lowpass");
signal = out.get('out_signal');

sig_before = out.get("out_signal_before_cascade");

t = signal.Time;
x = signal.Data;

t_prior = sig_before.Time;
x_prior = sig_before.Data;

% Plot
plot(t_prior, x_prior);
xlabel('Time (s)');
ylabel('Voltage (V)');
grid on;



% Plot
plot(t, x);
xlabel('Time (s)');
ylabel('RPM');
grid on;
Hold on;