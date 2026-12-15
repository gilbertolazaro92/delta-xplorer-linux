CXX ?= g++
CPPFLAGS += $(shell pkg-config --cflags sdl2)
CXXFLAGS ?= -O2 -std=c++11 -Wall -Wextra -Wpedantic
LDLIBS += $(shell pkg-config --libs sdl2) -lGL
.PHONY: all clean test i686
all: delta-xplorer
HEADERS := $(wildcard src/*.hpp)
delta-xplorer: src/main.cpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp -o $@ $(LDFLAGS) $(LDLIBS)
test:
	$(CXX) $(CXXFLAGS) tests/rng.cpp -o /tmp/dx-rng-test
	/tmp/dx-rng-test
	$(CXX) $(CXXFLAGS) tests/world.cpp -o /tmp/dx-world-test
	/tmp/dx-world-test
	$(CXX) $(CXXFLAGS) tests/plan.cpp -o /tmp/dx-plan-test
	/tmp/dx-plan-test
	$(CXX) $(CXXFLAGS) tests/interior.cpp -o /tmp/dx-interior-test
	/tmp/dx-interior-test
	$(CXX) $(CXXFLAGS) tests/save.cpp -o /tmp/dx-save-test
	/tmp/dx-save-test
	$(CXX) $(CXXFLAGS) tests/physics.cpp -o /tmp/dx-physics-test
	/tmp/dx-physics-test
	$(CXX) $(CXXFLAGS) tests/subway.cpp -o /tmp/dx-subway-test
	/tmp/dx-subway-test
	$(CXX) $(CXXFLAGS) tests/heights.cpp -o /tmp/dx-heights-test
	/tmp/dx-heights-test
	$(CXX) $(CXXFLAGS) tests/visibility.cpp -o /tmp/dx-visibility-test
	/tmp/dx-visibility-test
	$(CXX) $(CXXFLAGS) tests/architecture.cpp -o /tmp/dx-architecture-test
	/tmp/dx-architecture-test
	$(CXX) $(CXXFLAGS) tests/architecture_reference.cpp -o /tmp/dx-architecture-reference-test
	/tmp/dx-architecture-reference-test
	$(CXX) $(CXXFLAGS) tests/surfaces.cpp -o /tmp/dx-surfaces-test
	/tmp/dx-surfaces-test
	$(CXX) $(CXXFLAGS) tests/weather.cpp -o /tmp/dx-weather-test
	/tmp/dx-weather-test
	$(CXX) $(CXXFLAGS) tests/spatial.cpp -o /tmp/dx-spatial-test
	/tmp/dx-spatial-test
	$(CXX) $(CXXFLAGS) tests/audio.cpp -o /tmp/dx-audio-test
	/tmp/dx-audio-test
	$(CXX) $(CXXFLAGS) tests/furnishing.cpp -o /tmp/dx-furnishing-test
	/tmp/dx-furnishing-test
	$(CXX) $(CXXFLAGS) tests/octagon.cpp -o /tmp/dx-octagon-test
	/tmp/dx-octagon-test
	$(CXX) $(CXXFLAGS) tests/metro.cpp -o /tmp/dx-metro-test
	/tmp/dx-metro-test
	$(CXX) $(CXXFLAGS) tests/settings.cpp -o /tmp/dx-settings-test
	/tmp/dx-settings-test
	$(CXX) $(CXXFLAGS) tests/navigation.cpp -o /tmp/dx-navigation-test
	/tmp/dx-navigation-test
	$(CXX) $(CXXFLAGS) tests/metro_audio.cpp -o /tmp/dx-metro-audio-test
	/tmp/dx-metro-audio-test
	$(CXX) $(CXXFLAGS) tests/road_markings.cpp -o /tmp/dx-road-markings-test
	/tmp/dx-road-markings-test
	$(CXX) $(CXXFLAGS) tests/pedestrian_route.cpp -o /tmp/dx-pedestrian-route-test
	/tmp/dx-pedestrian-route-test
	$(CXX) $(CXXFLAGS) tests/walk_clearance.cpp -o /tmp/dx-walk-clearance-test
	/tmp/dx-walk-clearance-test
	$(CXX) $(CXXFLAGS) tests/city_map.cpp -o /tmp/dx-city-map-test
	/tmp/dx-city-map-test
	$(CXX) $(CXXFLAGS) tests/map_picking.cpp -o /tmp/dx-map-picking-test
	/tmp/dx-map-picking-test
	$(CXX) $(CXXFLAGS) tests/sky_objects.cpp -o /tmp/dx-sky-objects-test
	/tmp/dx-sky-objects-test
	$(CXX) $(CXXFLAGS) tests/thunder.cpp -o /tmp/dx-thunder-test
	/tmp/dx-thunder-test
	$(CXX) $(CXXFLAGS) tests/footsteps.cpp -o /tmp/dx-footsteps-test
	/tmp/dx-footsteps-test
	$(CXX) $(CXXFLAGS) tests/entrance_facade.cpp -o /tmp/dx-entrance-facade-test
	/tmp/dx-entrance-facade-test
	$(CXX) $(CXXFLAGS) tests/facade_windows.cpp -o /tmp/dx-facade-windows-test
	/tmp/dx-facade-windows-test
	$(CXX) $(CXXFLAGS) tests/park.cpp -o /tmp/dx-park-test
	/tmp/dx-park-test
	$(CXX) $(CXXFLAGS) tests/terrain.cpp -o /tmp/dx-terrain-test
	/tmp/dx-terrain-test
	$(CXX) $(CXXFLAGS) tests/river.cpp -o /tmp/dx-river-test
	/tmp/dx-river-test
	$(CXX) $(CXXFLAGS) tests/exterior_physics.cpp -o /tmp/dx-exterior-physics-test
	/tmp/dx-exterior-physics-test
	$(CXX) $(CXXFLAGS) tests/city_elevation.cpp -o /tmp/dx-city-elevation-test
	/tmp/dx-city-elevation-test
	$(CXX) $(CXXFLAGS) tests/elevated_index.cpp -o /tmp/dx-elevated-index-test
	/tmp/dx-elevated-index-test
	$(CXX) $(CXXFLAGS) tests/terrace_mesh.cpp -o /tmp/dx-terrace-mesh-test
	/tmp/dx-terrace-mesh-test
	$(CXX) $(CXXFLAGS) tests/elevated_restore.cpp -o /tmp/dx-elevated-restore-test
	/tmp/dx-elevated-restore-test
	$(CXX) $(CXXFLAGS) tests/elevated_visit.cpp -o /tmp/dx-elevated-visit-test
	/tmp/dx-elevated-visit-test
	$(CXX) $(CXXFLAGS) tests/elevated_save.cpp -o /tmp/dx-elevated-save-test
	/tmp/dx-elevated-save-test
	$(CXX) $(CXXFLAGS) tests/view_frame.cpp -o /tmp/dx-view-frame-test
	/tmp/dx-view-frame-test
	$(CXX) $(CXXFLAGS) tests/mouse_look.cpp -o /tmp/dx-mouse-look-test
	/tmp/dx-mouse-look-test
	$(CXX) $(CXXFLAGS) tests/mouse_look.cpp -o /tmp/dx-mouse-look-test
	/tmp/dx-mouse-look-test
	$(CXX) $(CXXFLAGS) tests/elevated_route.cpp -o /tmp/dx-elevated-route-test
	/tmp/dx-elevated-route-test
	$(CXX) $(CXXFLAGS) tests/elevated_metro.cpp -o /tmp/dx-elevated-metro-test
	/tmp/dx-elevated-metro-test
	$(CXX) $(CXXFLAGS) -pthread tests/elevated_runtime.cpp -o /tmp/dx-elevated-runtime-test
	/tmp/dx-elevated-runtime-test
	$(CXX) $(CXXFLAGS) tests/facade_mesh.cpp -o /tmp/dx-facade-mesh-test
	/tmp/dx-facade-mesh-test
	$(CXX) $(CXXFLAGS) tests/elevated_scene.cpp -o /tmp/dx-elevated-scene-test
	/tmp/dx-elevated-scene-test
i686: delta-xplorer-i686
delta-xplorer-i686: src/main.cpp $(HEADERS)
	$(CXX) -m32 -march=i686 -mfpmath=387 $(CPPFLAGS) $(CXXFLAGS) src/main.cpp -o delta-xplorer-i686 $(LDFLAGS) $(LDLIBS)
clean:
	rm -f delta-xplorer delta-xplorer-i686
