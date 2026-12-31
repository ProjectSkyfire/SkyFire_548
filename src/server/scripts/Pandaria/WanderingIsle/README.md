# Wandering Isle

The island is organized by geographic quest hubs. The central Temple of Five
Dawns belongs to the north section. A scene belongs to the region where it
starts; travel across a boundary does not duplicate its controller.

| File | Quest hubs and scenes |
| --- | --- |
| `zone_wandering_isle_north.cpp` | Shang Xi Training Grounds, Tranquil Grotto, Fu's Pond, Dawning Valley, Temple of Five Dawns, faction choice |
| `zone_wandering_isle_east.cpp` | Singing Pools, Pool of Reflection, Dai-Lo Farmstead, Wugou |
| `zone_wandering_isle_west.cpp` | Fe-Feng Village, Morning Breeze Village, Chamber of Whispers, Ridge of Laughing Winds, Wood of Staves, balloon journey |
| `zone_wandering_isle_south.cpp` | Mandori Village gates, Pei-Wu Forest, Forlorn Hut, Wreck of the Skyseeker, Shen-zin Su's healing |
| `zone_wandering_isle.cpp` | Existing loader entry point, island-wide story phases, carts and Jojo scenes shared by several regions, ownership helpers |

Each regional header groups the scene decisions and state used by that region
and its tests. Movement tables used by only one scene stay in its implementation.
The east header exposes the cart route tables used by the route regression tests.
The common header contains shared actor lookup and registration declarations.

Keep database script names stable when reorganizing implementations. The common
loader preserves the established registration order, including player hooks.
Regional namespaces keep unrelated scene state and helper names separate.

Quest timing, dialogue, routes, credits, recovery, phasing and script bindings are
unchanged by the reorganization. Database corrections belong in descriptive
files under `sql/pending_updates/<database>/`.
