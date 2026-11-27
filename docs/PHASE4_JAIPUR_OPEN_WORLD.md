# Phase 4: Complete Jaipur Open World Development
## Environment Architecture, Road Graph & Mobile Streaming Specification
**Project**: *RAJASTHAN: THE DESERT UNDERWORLD*  
**Engine**: Unreal Engine 5.4+  
**Target Platform**: Android-First Open World (with PC Cinematic Scalability)

---

### 1. Executive Summary & Territory Overview

The Jaipur open-world region covers **144 square kilometers** ($12\text{ km} \times 12\text{ km}$) spanning dense urban street corridors, historic medieval citadels, commercial boulevards, transit centers, and arid Thar desert outskirts.

```
                    [ 0: Amer Fortress ] (Hilltop Citadel & Pass)
                            │
                            │ (Amer Road Causeway)
                            ▼
                    [ 1: Jal Mahal ] (Man Sagar Water Palace)
                            │
                            │
                            ▼
               [ 2: Zorawar Singh Gate ] (North Pink City Portal)
                            │
                            ▼
      [ 6: Chhoti Chaupar ] ── [ 3: Badi Chaupar ] (Hawa Mahal Center)
              │                    │
              │                    │ (Bazaar Arcade)
              ▼                    ▼
      [ 7: Ajmeri Gate ]    [ 4: Johari Bazaar ] (Jewelry & Hawala Hub)
              │                    │
              │                    ▼
              │             [ 5: Sanganeri Gate ] (South Portal)
              ▼                    │
      [ 8: MI Road ] ──────────────┘
      (Commercial Spine)
              │
              ├── [ 9: Sindhi Camp Bus Terminal ]
              │
              ▼
   [ 10: Jaipur Junction Flyover ]
              │
              ▼
   [ 11: NH48 Highway Bypass ]
              │
              ▼
   [ 12: Thar Desert Outskirts ] (Smuggler Badlands & Outpost)
```

---

### 2. District Topology & Major Landmarks

| District | Character & Architecture | Key POIs & Gameplay Value |
| :--- | :--- | :--- |
| **Pink City Core** | Terracotta sandstone facades, ornate *jharokha* balconies, wide colonnaded sidewalks. | **Hawa Mahal**, **City Palace**, **Jantar Mantar**, **Central Kotwali Police Station**, **Protagonist Haveli Safehouse**. |
| **Johari Bazaar** | Crowded traditional jeweler market with sheltered arcade verandas. | Black market hawala brokers, bullion vaults, and jewelry heist targets. Enterable interior: `JewelryStoreVault`. |
| **Bapu Bazaar** | Bustling textile market with vibrant pink porticos and street vendor carts. | Mojari shops, perfume stalls, and tea stalls. Enterable interior: `ChaiStallDhaba`. |
| **MI Road** | Wide arterial boulevard with art-deco buildings, bank headquarters, and showrooms. | Modern commerce and underworld front businesses. Enterable interior: `ChopShopGarage`. |
| **Amer Fortress** | Massive sandstone walls ascending the rocky Aravalli hillside overlooking Maota Lake. | High-security cartel fortress and ancient underground tunnels. Enterable interior: `AmerFortressCellar`. |
| **Jal Mahal Lake** | Panoramic lake causeway with the submerged red sandstone palace in the center. | High-speed vehicle cruising, scenic boat access points, and meeting spots. |
| **Sindhi Camp & Railway** | Dense transport hub with interstate buses, auto-rickshaw ranks, rail flyovers, and cargo yards. | Contraband drop points, luggage lockers, and getaway routes. |
| **Bypass Highway (NH48)** | Multi-lane elevated flyovers, toll barriers, truck stops, and petrol pumps. | High-speed vehicle chases and long-distance smuggling runs. Enterable interior: `PetrolPumpStore`. |
| **Thar Desert Outskirts** | Arid sand dunes, acacia/khejri thorn bushes, dried riverbeds, and brick kilns. | Off-road 4x4 driving, cartel weapon drops, and clandestine airstrip. |

---

### 3. Graph-Based Road Network & GPS Pathfinding

All vehicular and pedestrian navigation is powered by `URajasthanRoadNetwork`:
- **13 Master Arterial Nodes**: Form a bidirectionally connected metropolitan transit graph.
- **Pathfinding Engine**: Real-time Dijkstra shortest-path solver returning ordered `TArray<FVector>` waypoints, total travel distance (meters), and estimated drive time (seconds) at designated speed limits.
- **Flyover Layering**: Node 10 (`Jaipur Junction Flyover`) is tagged as `bIsFlyover = true`, allowing elevated vehicle navigation over ground-level railway tracks.

---

### 4. Enterable Building Interiors (`ARajasthanInteriorPortal`)

Enterable buildings use an interactive portal system implementing `IRajasthanInteractableInterface`:
1. Player approaches entrance door -> `UPlayerInteractionComponent` scans portal and prompts: *"Enter [Building Name]"*.
2. Tapping the Interact button executes `ExecuteTransition()`:
   - Smooth camera indoor mode transition (`UPlayerCameraComponent::SetIndoorMode(true)` closes in to 180cm).
   - Teleports character to `InteriorSpawnTransform`.
   - Broadcasts `OnPlayerTransition` event for audio reverberation and room streaming.
3. Exiting via the door reverses camera zoom and returns player to the street exterior.

#### Supported Phase 4 Interiors:
1. `SafehouseHaveli`: Protagonist flat with wardrobe customizer, weapon workbench, and radio.
2. `JewelryStoreVault`: Johari Bazaar diamond showroom and heavy steel rear vault.
3. `ChaiStallDhaba`: Bapu Bazaar roadside tea stall and rustic Rajasthani dhaba.
4. `ChopShopGarage`: Industrial warehouse with hydraulic car lifts and illegal spray booths.
5. `PetrolPumpStore`: Highway 24/7 convenience store with snack aisles and cash register.
6. `PoliceStationLockup`: Kotwali precinct with front reception, interrogation desk, and jail cells.
7. `AmerFortressCellar`: Medieval vaulted stone catacomb beneath the citadel ramparts.

---

### 5. Mobile-First World Streaming & Quality Tiers

World partition and streaming are managed by `URajasthanWorldStreamingSubsystem`:

| Scalability Tier | Target Device SoC | Culling Distance | Max Active Cells | Shadow / Lighting Quality | Target FPS |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Very Low** | Helio G99 / Adreno 610 | **80 meters** | 2 cells | Static lighting only, no CSM | **30 FPS** |
| **Low** | Snapdragon 695 / Mali G57 | **150 meters** | 3 cells | 1-cascade CSM, simple materials | **30 FPS** |
| **Medium** | Snapdragon 778G / Dimensity 7050 | **250 meters** | 4 cells | 2-cascade CSM, post-processing | **45 FPS** |
| **High** | Snapdragon 8 Gen 2 / Dimensity 9200 | **400 meters** | 6 cells | 3-cascade CSM, Clustered Reflections | **60 FPS** |
| **Ultra** | Snapdragon 8 Gen 3 / Dimensity 9300 | **650 meters** | 8 cells | Full Mobile HDR, MSAA 2x | **60 FPS** |

---

### 6. Dynamic Day/Night & Desert Atmospheric Simulation

`ARajasthanEnvironmentManager` coordinates with `ARajasthanGameState::TimeOfDayHours`:
- **Sun Rotation**: Computes realistic solar pitch angle ($0^\circ$ sunrise, $90^\circ$ noon, $180^\circ$ sunset).
- **Golden Hour Warmth**: Directional light intensity ramps smoothly up to 8.0 lux with atmospheric Rayleigh scattering.
- **Street Lighting Network**: Street lamps, neon bazaar signage, and palace floodlights switch **ON** automatically at 18:30 (dusk) and **OFF** at 05:30 (dawn).
- **Thar Dust Effects**: Dynamic fog density and particle intensity control simulating afternoon sand flurries and dust storms.

---

### 7. Phase 2 Map & Minimap Integration

- **World Space to UV Projection**:
  $$U = \frac{X - (-1000000)}{1200000}, \quad V = 1.0 - \left(\frac{Y - (-500000)}{1200000}\right)$$
- **Reversible Coordinate Mapping**: Tapping any location on `URajasthanWorldMapWidget` translates screen UV coordinates into precise 3D world targets and updates the GPS road route on `URajasthanMinimapWidget`.
