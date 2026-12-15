load("PartC_Desktop_Run01.mat","PartC_Position_HW");

t = PartC_Position_HW.time;
ref_pos = PartC_Position_HW.signals(1).values;
ref_input = [t(:),ref_pos(:)];

