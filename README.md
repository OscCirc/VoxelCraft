# VoxelCraft

A voxel world built in C++ with Unreal Engine 5.8.

![A grass-covered stone arch spanning a floating island in VoxelCraft](Resources/Screenshots/VoxelWorld.png)

## V0.1 · Voxel World

The islands above use three block types — grass, dirt, and stone. The greedy mesher combines adjacent faces of the same block type into larger quads. A texture array lets the grass blocks use different textures on the top, sides, and bottom while keeping the same texel density across the arch.

| Module | Implementation |
| --- | --- |
| [World](Source/VoxelCraft/VoxelCore/VoxelWorld.h) | Each 16 \* 16 * 128 column holds eight $16^3$ sections. Block coordinates span positive and negative X and Y. |
| [Meshing](Source/VoxelCraft/VoxelCore/Meshing/ChunkMesher.cpp) | Naive, culled, and greedy mesh builders. The latter two check neighboring sections to hide shared faces. |
| [Rendering](Source/VoxelCraft/VoxelRendering/VoxelSectionPreview.cpp) | One procedural mesh component per section. Edits rebuild the affected section and any neighbors that share the edited face. |

## Open the showcase

1. Build the `VoxelCraftEditor` target in **Development Editor** and open `VoxelCraft.uproject` in UE 5.8.
2. Open [L_VoxelWorld](Content/VoxelCraft/Maps/L_VoxelWorld.umap) under `Content/VoxelCraft/Maps`.
3. Press **Play** to see the islands from the showcase camera.

## Compare meshes

The islands are a fixed scene. For an interactive comparison, place a `VoxelSectionPreview` actor in a lit level and assign `M_VoxelOpaque` to **Opaque Materials**. Toggle **Use Greedy** and switch the viewport to **Wireframe** to see which faces merge. The Output Log reports the quad count for each section.
