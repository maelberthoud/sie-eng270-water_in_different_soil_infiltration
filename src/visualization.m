% select files from the current folder
files = dir('theta_file_instant_*.csv');

% sort alphabetically by name
[~, idx] = sort({files.name});
files = files(idx);

if isempty(files)
    error('Any file found in the corrent folder.');
end

% creating two matrix to then do a graph of the water content profile on z
z_depth = (0:(30 - 1)) * 2; 
profilesAll = zeros(numel(z_depth), numel(files));
Labels = strings(1, numel(files));

% calculating the general max and min of the profile mean to then do the
% normalization
MXZmin = inf;
MXZmax = -inf;
for idx = 1:numel(files)
    tmp = readmatrix(files(idx).name);
    tmp_3D = reshape(tmp, 30, 30, 30);
    M_xz_tmp = squeeze(mean(permute(tmp_3D, [1, 3, 2]), 2));
    MXZmin = min(MXZmin, min(M_xz_tmp(:)));
    MXZmax = max(MXZmax, max(M_xz_tmp(:)));
end

% starting the video of the evolution's animation called
% "water_absorption"
vid = VideoWriter('water_absorption.mp4', 'Motion JPEG AVI'); 
vid.FrameRate = 10; 
open(vid);

% creating the figure with fixed dimensios to then recall at evry iteration
fig = figure('Color', [1, 1, 1], 'Position', [100, 100, 950, 700], 'Visible', 'off');

% doing the iteration on every instant we have the file .csv of
for i = 1:numel(files)
    % reading the files .csv with the concentrations per cm^3 created in C
    M = readmatrix(files(i).name);
        
    % reshaping the data in a 3D matrix with the correct axes: [x, y, z] = [30, 30, 30]
    M3D = reshape(M, 30, 30, 30);
    N = permute(M3D, [1, 3, 2]);
        
    % doing the mean of the data long the y-axis and making the 2D matrix
    M_xz = squeeze(mean(N, 2)); 

    % normalization of data in the interval [0, 1] for the plot
    if MXZmax > MXZmin
        MXZ_norm = (double(M_xz) - MXZmin) ./ (MXZmax - MXZmin);
    else
        MXZ_norm = zeros(size(M_xz));
    end
        
    % creating the size vector and the coordinates matrix
    [mx, mz] = size(MXZ_norm);
    [X, Z] = meshgrid(0:(mx-1), 0:(mz-1));
    X = 2 * X;
    Z = 2 * Z;
        
    % creation of a figure with axes, which will be kept "on"
    clf(fig);
    ax = axes(fig);
    hold(ax, 'on');
    
    % coordinate vectors and grid for MXZ_norm (size: mx x mz = 30 x 50)
    [mx, mz] = size(MXZ_norm);
    [X, Z] = meshgrid(0:(mx-1), 0:(mz-1));
    X = 2 * X;
    Z = 2 * Z;
    
    % transpose MXZ_norm to match [X, Z]
    MTrans = MXZ_norm.';
    
    % discretization of the concentrations
    nIsosurf = 21;
    IsoConc = linspace(0.05, 0.90, nIsosurf);
    
    % gradient of blue for the isosurfaces 
    cLight = [0.65, 0.85, 0.98];
    cDark  = [0.02, 0.12, 0.45];
    colors = [linspace(cLight(1), cDark(1), nIsosurf)', ...
              linspace(cLight(2), cDark(2), nIsosurf)', ...
              linspace(cLight(3), cDark(3), nIsosurf)'];
 
    % plotting the bands between consecutive concentration thresholds
    for j = 1:(nIsosurf - 1)
        [~, hBand] = contourf(ax, X, Z, MTrans, [IsoConc(j), IsoConc(j+1)], 'LineColor', 'none');
        if ~isempty(hBand)
            hBand.FaceColor = colors(j, :);
        end
    end
    
    % contour lines for each isoconcentration threshold
    for k = 1:(nIsosurf -1)
        [~, hLine] = contour(ax, X, Z, MTrans, [IsoConc(k), IsoConc(k)], ...
            'LineColor', colors(k, :), 'LineWidth', 0.8);
    end
    
    % ground line at z = 0
    xMax = 60;
    plot(ax, [0, xMax], [0, 0], 'Color', [0.15, 0.15, 0.15], 'LineWidth', 1.5);
    
    % set the axis scale and numerical limits
    daspect(ax, [1 1 1]);
    
    % calculating the instant time of every frame of the video and managing
    % the aesthetics of the picture

    totalMinutes = (i - 1) * 15;
    hours = floor(totalMinutes / 60);
    minutes = mod(totalMinutes, 60);
    time_inst = sprintf('%dh%dmin', hours, minutes);

    set(ax, 'YDir', 'reverse');
    xlim(ax, [0 60]);
    ylim(ax, [0 60]);
    grid(ax, 'on');
    box(ax, 'on');
    xlabel(ax, 'x (cm)');
    ylabel(ax, 'z (cm)');
    title(ax, 'Water absorption in the soil', 'FontWeight', 'bold');
    subtitle(ax, time_inst, 'FontWeight', 'bold')

    % creating a the legend of the real concentration on the right side of the graph
    colormap(ax, colors(1:end-1, :));
    cb = colorbar(ax, 'eastoutside');
    cb.Direction = 'reverse';
    
    valMin = MXZmin + IsoConc(1)   * (MXZmax - MXZmin);
    valMax = MXZmin + IsoConc(end) * (MXZmax - MXZmin);
    caxis(ax, [valMin, valMax]);
    cb.Label.String = 'volumetric water content';

    % creating one frame for the video with the figure i (and putting it 20
    % times to making the image staying 2 seconds
    drawnow;
    frame = getframe(fig);
    for r = 1:20
        writeVideo(vid, frame);
    end

    % doing the mean long the x-axis to get the profile of the
    % concentration on z in one matrix (30 x nr. of instants)
    profilesAll(:, i) = mean(M_xz, 1).';
    Labels(i) = time_inst;
end

close(vid);

% eventually plotting all the profile of the vertical concentration on a graph
Prof = figure('Color', [1, 1, 1], 'Position', [100, 100, 900, 750], 'Visible','off');
axProf = axes(Prof);
hold(axProf, 'on');

for k = 1:numel(files)
    plot(axProf, profilesAll(:, k), z_depth, '-o', 'LineWidth', 1.5, 'MarkerSize', 3.5);
end

set(axProf, 'YDir', 'reverse');
grid(axProf, 'on');
box(axProf, 'on');
xlabel(axProf, 'Mean concentration');
ylabel(axProf, 'z (cm)');
title(axProf, 'Vertical concentration profile');
legend(axProf, Labels, 'Location', 'best');

print(Prof, 'vertical_concentration_profile.png', '-dpng', '-r300');
