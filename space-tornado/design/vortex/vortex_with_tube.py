"""
Vortex Base Collar with 4" Tube - Assembly Visualization
Shows the vortex base collar with a transparent 4" tube connected on top.
"""

import numpy as np
import trimesh
from pathlib import Path

# All measurements in inches, converted to mm for STL
INCH_TO_MM = 25.4

# Base collar design parameters (from v4)
INNER_DIAMETER = 3.0    # smaller inner circle (was 4.0)
OUTER_DIAMETER = 6.0    
HEIGHT = 2.5            
FLOOR_THICKNESS = 0.25  

# Ramp-slot parameters  
NUM_SLOTS = 6
SLOT_ANGULAR_WIDTH = 35  
RAMP_ANGLE = -45         # INVERTED direction (negative = opposite tangent)
RAMP_SLOPE = 45          # 45 degree upward slope (was 15)
RAMP_INNER_EXTENSION = 0.75  

# Torch entry
TORCH_HOLE_DIAMETER = 0.5

# Tube parameters (as per AIRFLOW-DESIGN.md)
TUBE_INNER_DIAMETER = 4.0   # 4" tube
TUBE_WALL_THICKNESS = 0.125  # ~1/8" wall thickness (typical for acrylic/polycarbonate)
TUBE_HEIGHT = 24.0           # 24" height as recommended in design doc


def mm(inches):
    """Convert inches to mm"""
    return inches * INCH_TO_MM


def create_spiral_ramp_slot(slot_index, outer_r, inner_r, height, floor_t):
    """Create a single spiral ramp slot"""
    base_angle = (2 * np.pi / NUM_SLOTS) * slot_index
    slot_angular_width_rad = np.radians(SLOT_ANGULAR_WIDTH)
    ramp_angle_rad = np.radians(RAMP_ANGLE)
    slope_rad = np.radians(RAMP_SLOPE)
    
    inner_extension = mm(RAMP_INNER_EXTENSION)
    
    slot_outer_r = outer_r + 5
    slot_inner_r = inner_r - inner_extension
    slot_length = slot_outer_r - slot_inner_r
    
    slot_width = slot_angular_width_rad * ((outer_r + inner_r) / 2)
    
    slot_height_outer = mm(1.8)
    slot_height_inner = slot_height_outer * 0.6
    
    outer_z_bottom = floor_t
    outer_z_top = floor_t + slot_height_outer
    
    z_rise = np.tan(slope_rad) * slot_length
    inner_z_bottom = floor_t + z_rise
    inner_z_top = inner_z_bottom + slot_height_inner
    
    outer_half_w = slot_width / 2
    inner_half_w = slot_width * 0.7 / 2
    
    vertices = np.array([
        [slot_outer_r, -outer_half_w, outer_z_bottom],
        [slot_outer_r, outer_half_w, outer_z_bottom],
        [slot_outer_r, -outer_half_w, outer_z_top],
        [slot_outer_r, outer_half_w, outer_z_top],
        [slot_inner_r, -inner_half_w, inner_z_bottom],
        [slot_inner_r, inner_half_w, inner_z_bottom],
        [slot_inner_r, -inner_half_w, inner_z_top],
        [slot_inner_r, inner_half_w, inner_z_top],
    ])
    
    faces = np.array([
        [0, 4, 5], [0, 5, 1],
        [2, 3, 7], [2, 7, 6],
        [0, 1, 3], [0, 3, 2],
        [4, 6, 7], [4, 7, 5],
        [0, 2, 6], [0, 6, 4],
        [1, 5, 7], [1, 7, 3],
    ])
    
    slot_mesh = trimesh.Trimesh(vertices=vertices, faces=faces)
    
    rot_ramp = trimesh.transformations.rotation_matrix(ramp_angle_rad, [0, 0, 1])
    slot_mesh.apply_transform(rot_ramp)
    
    rot_pos = trimesh.transformations.rotation_matrix(base_angle, [0, 0, 1])
    slot_mesh.apply_transform(rot_pos)
    
    return slot_mesh


def create_ramp_deflector(slot_index, outer_r, inner_r, height, floor_t):
    """Create the angled deflector surface"""
    base_angle = (2 * np.pi / NUM_SLOTS) * slot_index
    slot_angular_width_rad = np.radians(SLOT_ANGULAR_WIDTH)
    ramp_angle_rad = np.radians(RAMP_ANGLE)
    slope_rad = np.radians(RAMP_SLOPE)
    
    inner_extension = mm(RAMP_INNER_EXTENSION)
    
    ramp_length = (outer_r - inner_r) + inner_extension * 0.8
    ramp_thickness = mm(0.2)
    ramp_height = mm(1.5)
    
    z_rise = np.tan(slope_rad) * ramp_length * 0.5
    
    ramp = trimesh.creation.box(extents=[ramp_length, ramp_thickness, ramp_height])
    
    tilt = trimesh.transformations.rotation_matrix(slope_rad * 0.3, [0, 1, 0])
    ramp.apply_transform(tilt)
    
    ramp_r = inner_r - inner_extension * 0.3 + ramp_length / 2
    ramp_z = floor_t + z_rise + ramp_height / 2
    
    slot_width = slot_angular_width_rad * ((outer_r + inner_r) / 2)
    y_offset = slot_width * 0.35
    
    rot_ramp = trimesh.transformations.rotation_matrix(ramp_angle_rad, [0, 0, 1])
    ramp.apply_transform(rot_ramp)
    
    ramp.apply_translation([ramp_r, y_offset, ramp_z])
    
    rot_pos = trimesh.transformations.rotation_matrix(base_angle, [0, 0, 1])
    ramp.apply_transform(rot_pos)
    
    return ramp


def generate_vortex_base():
    """Generate the vortex base collar"""
    
    outer_r = mm(OUTER_DIAMETER / 2)
    inner_r = mm(INNER_DIAMETER / 2)
    height = mm(HEIGHT)
    floor_t = mm(FLOOR_THICKNESS)
    torch_r = mm(TORCH_HOLE_DIAMETER / 2)
    inner_ext = mm(RAMP_INNER_EXTENSION)
    
    # Outer cylinder
    outer_cyl = trimesh.creation.cylinder(radius=outer_r, height=height, sections=72)
    outer_cyl.apply_translation([0, 0, height/2])
    
    # Inner hollow
    hollow_r = inner_r - inner_ext
    inner_height = height - floor_t + 0.1
    inner_cyl = trimesh.creation.cylinder(radius=hollow_r, height=inner_height, sections=72)
    inner_cyl.apply_translation([0, 0, floor_t + inner_height/2])
    
    base = outer_cyl.difference(inner_cyl)
    
    # Cut slots
    for i in range(NUM_SLOTS):
        slot = create_spiral_ramp_slot(i, outer_r, inner_r, height, floor_t)
        base = base.difference(slot)
    
    # Add deflector ramps
    for i in range(NUM_SLOTS):
        ramp = create_ramp_deflector(i, outer_r, inner_r, height, floor_t)
        base = base.union(ramp)
    
    # Torch hole
    torch_cyl = trimesh.creation.cylinder(radius=torch_r, height=floor_t * 3, sections=32)
    torch_cyl.apply_translation([0, 0, floor_t / 2])
    base = base.difference(torch_cyl)
    
    # Tube seating lip
    lip_height = mm(0.3)
    lip_inner_r = inner_r - mm(0.1)
    lip_outer_r = inner_r + mm(0.15)
    
    lip_outer = trimesh.creation.cylinder(radius=lip_outer_r, height=lip_height, sections=72)
    lip_inner = trimesh.creation.cylinder(radius=lip_inner_r, height=lip_height + 1, sections=72)
    lip_outer.apply_translation([0, 0, height + lip_height/2])
    lip_inner.apply_translation([0, 0, height + lip_height/2])
    lip = lip_outer.difference(lip_inner)
    
    base = base.union(lip)
    
    return base


def generate_tube():
    """Generate the 4" transparent tube"""
    
    tube_outer_r = mm(TUBE_INNER_DIAMETER / 2 + TUBE_WALL_THICKNESS)
    tube_inner_r = mm(TUBE_INNER_DIAMETER / 2)
    tube_height = mm(TUBE_HEIGHT)
    base_height = mm(HEIGHT)
    
    # Create tube as hollow cylinder
    outer_cyl = trimesh.creation.cylinder(radius=tube_outer_r, height=tube_height, sections=72)
    inner_cyl = trimesh.creation.cylinder(radius=tube_inner_r, height=tube_height + 2, sections=72)
    
    tube = outer_cyl.difference(inner_cyl)
    
    # Position tube sitting on top of the base collar
    tube.apply_translation([0, 0, base_height + tube_height/2])
    
    return tube


def main():
    output_dir = Path(__file__).parent / "output"
    output_dir.mkdir(exist_ok=True)
    
    print("=" * 60)
    print("VORTEX BASE COLLAR WITH 4\" TUBE ASSEMBLY")
    print("=" * 60)
    
    # Generate base
    print("\nGenerating vortex base collar...")
    vortex_base = generate_vortex_base()
    
    # Assign color to base (orange/copper color)
    vortex_base.visual.face_colors = [204, 102, 0, 255]  # RGBA
    
    # Generate tube
    print("Generating 4\" tube (24\" height)...")
    tube = generate_tube()
    
    # Assign semi-transparent blue color to tube
    tube.visual.face_colors = [100, 180, 255, 80]  # RGBA with transparency
    
    # Combine into scene
    print("Creating assembly scene...")
    scene = trimesh.Scene()
    scene.add_geometry(vortex_base, node_name='base_collar')
    scene.add_geometry(tube, node_name='tube')
    
    # Export individual parts
    stl_base = output_dir / "vortex_base_with_tube_base.stl"
    vortex_base.export(str(stl_base))
    print(f"\nExported base: {stl_base}")
    
    stl_tube = output_dir / "vortex_base_with_tube_tube.stl"
    tube.export(str(stl_tube))
    print(f"Exported tube: {stl_tube}")
    
    # Export combined assembly as GLB (supports colors/transparency)
    glb_path = output_dir / "vortex_assembly_with_tube.glb"
    scene.export(str(glb_path))
    print(f"Exported assembly: {glb_path}")
    
    # Also export combined OBJ
    combined = trimesh.util.concatenate([vortex_base, tube])
    obj_path = output_dir / "vortex_assembly_with_tube.obj"
    combined.export(str(obj_path))
    print(f"Exported combined OBJ: {obj_path}")
    
    # Print stats
    print("\n" + "=" * 60)
    print("ASSEMBLY STATISTICS")
    print("=" * 60)
    
    base_bounds = vortex_base.bounds
    base_dims = base_bounds[1] - base_bounds[0]
    print(f"\nBase Collar Dimensions:")
    print(f"  Width/Depth: {base_dims[0]:.1f} mm ({base_dims[0]/INCH_TO_MM:.2f}\")")
    print(f"  Height: {base_dims[2]:.1f} mm ({base_dims[2]/INCH_TO_MM:.2f}\")")
    
    tube_bounds = tube.bounds
    tube_dims = tube_bounds[1] - tube_bounds[0]
    print(f"\n4\" Tube Dimensions:")
    print(f"  Outer Diameter: {tube_dims[0]:.1f} mm ({tube_dims[0]/INCH_TO_MM:.2f}\")")
    print(f"  Height: {tube_dims[2]:.1f} mm ({tube_dims[2]/INCH_TO_MM:.2f}\")")
    
    total_height = mm(HEIGHT) + mm(TUBE_HEIGHT)
    print(f"\nTotal Assembly Height: {total_height:.1f} mm ({total_height/INCH_TO_MM:.2f}\")")
    
    print("\n" + "=" * 60)
    print("DESIGN NOTES (from AIRFLOW-DESIGN.md)")
    print("=" * 60)
    print(f"  • Tube height/diameter ratio: {TUBE_HEIGHT/TUBE_INNER_DIAMETER:.1f}x (recommended: 4-8x)")
    print(f"  • {NUM_SLOTS} tangential intake slots at {RAMP_ANGLE}° angle")
    print(f"  • Slots slope upward at {RAMP_SLOPE}° for spiral effect")
    print(f"  • Torch entry: {TORCH_HOLE_DIAMETER}\" hole in bottom center")
    print(f"  • Convection-driven (no fans required)")
    
    # Show the scene interactively (requires pyglet)
    try:
        print("\nOpening 3D viewer...")
        scene.show()
    except Exception as e:
        print(f"\nCouldn't open 3D viewer: {e}")
        print("You can view the .glb file in VS Code or an online viewer.")


if __name__ == "__main__":
    main()
