load("PartC_Speed_HW_Kp50_Ki50_20s.mat", "PartC_Speed_HW");

t = PartC_Speed_HW.time;
ref_speed = PartC_Speed_HW.signals(1).values;
speed_ref_input = [t(:), ref_speed(:)];
