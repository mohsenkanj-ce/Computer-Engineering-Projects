% Frequency response of the FPGA comb filter H(z) = 1 + z^-N
% compared with the zeros measured on the oscilloscope.

fs = 1e6;   % sampling frequency (Hz)
N  = 19;    % delay found from the first measured zero: N = fs / (2 * 26 kHz)

% Zeros measured on the FPGA output (Hz)
f_meas = [26 79 132 185 236 290 342 395 448 500] * 1e3;

% H(z) = 1 + z^-N  ->  b = [1 0 ... 0 1], no feedback
b = [1 zeros(1, N-1) 1];
a = 1;

[H, f] = freqz(b, a, 4096, fs);

figure;
plot(f/1000, abs(H)); hold on; grid on;
plot(f_meas/1000, zeros(size(f_meas)), 'ro');
xlabel('Frequency (kHz)'); ylabel('|H(f)|');
title(['Comb filter H(z) = 1 + z^{-' num2str(N) '}']);
legend('MATLAB freqz', 'Measured zeros');

% Theoretical zero locations up to fs/2
k = 0:N-1;
f_zero = (2*k + 1) * fs / (2*N);
f_zero = f_zero(f_zero <= fs/2);
