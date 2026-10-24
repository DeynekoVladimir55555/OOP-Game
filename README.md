# OOP-Game
Project for OOP subject


UML
@startuml
skinparam classAttributeIconSize 0

namespace Game {
    
    '' === ИЕРАРХИЯ ИГРОКОВ ===
    abstract class Player {
        # team_id: int
        # visible_distance: int
        # type: PlayerType
        # logger: Utils::Logger*
        # init(team_id: int, visible_distance: int, lg: Utils::Logger*, type: PlayerType): void
        + Player()
        + virtual ~Player()
        + virtual get_player_type(): PlayerType = 0
        + get_visible_distance(): int {query}
        + virtual get_units(): std::vector<Robot*> = 0 {query}
        + virtual make_turn(): bool = 0
        + virtual make_factory_turn(factories: const std::vector<Factory*>&): bool = 0
    }

    class Human {
        - unit: Robot*
        - is_dead: bool
        - visible_distance: int
        + Human()
        + ~Human()
        + init(team_id: int, visible_distance: int, lg: Utils::Logger*, cell: Cell2D*): void
        + get_player_type(): PlayerType override
        + make_turn(): bool override
        + make_factory_turn(factories: const std::vector<Factory*>&): bool override
        + get_units(): std::vector<Robot*> override {query}
    }

    class Bot {
        - units: std::vector<Robot*>
        - radar: Radar2D
        - rand: Randomizer
        - move(unit: Robot*): bool
        - attack(unit: Robot*, target: Robot*): bool
        - heal(unit: Robot*, target: Robot*): bool
        + Bot()
        + ~Bot()
        + init(team_id: int, lg: Utils::Logger*, cells: Cell2D**, count: int): void
        + get_player_type(): PlayerType override
        + make_turn(): bool override
        + make_factory_turn(factories: const std::vector<Factory*>&): bool override
        + add_unit(robot: Robot*): void
        + get_units(): std::vector<Robot*> override {query}
    }

    Player <|-- Human : наследует
    Player <|-- Bot : наследует

    '' === СТРУКТУРЫ И КОМАНДЫ ===
    class Team {
        - logger: Utils::Logger*
        - fog: FogManager*
        - teammates: std::vector<Player*>
        - factories: std::vector<Factory*>
        + Team()
        + init(lg: Utils::Logger*, map: Map2D*): void
        + add_player(player: Player*): void
        + make_turn(): bool
        + add_factory(factory: Factory*): void
        + start(): void
    }

    class Factory {
        - turn_count: int
        - active_turn: int
        - team_id: int
        - cells: std::vector<Cell2D*>
        - unit_prototype: Robot*
        - radar: Radar2D
        - rand: Randomizer
        - spawn_time(): bool
        + Factory()
        + ~Factory()
        + init(cell: Cell2D*, unit_prototype: Robot*, turn: int, team_id: int): void
        + spawn(): Robot*
    }

    class Level {
        - teams: std::vector<Team*>
        - map: Map2D*
        - logger: Utils::Logger*
        - renderer: Utils::Renderer*
        + Level()
        + ~Level()
        + init(lg: Utils::Logger*, render: Utils::Renderer*): void
        + start(): void
        + set_map(map: Map2D*): void
        + render(): void
    }

    '' === КАРТА И РАДАР ===
    class Map2D {
        - size: MapSize2D
        - map: Cell2D**
        + Map2D()
        + ~Map2D()
        + init(type: MapType2D, size: MapSize2D): void
        + get_cell(line: int, col: int): Cell2D* {query}
        + get_size(): MapSize2D {query}
        + reset_visibility(): void
    }

    class Cell2D {
        - pos: Position2D
        - unit: Robot*
        - status: CellStatus
        - up_cell: Cell2D*
        - right_cell: Cell2D*
        - down_cell: Cell2D*
        - left_cell: Cell2D*
        - passability: size_t
        - visibility: VisibleStatus
        + Cell2D()
        + init(x: int, y: int): void
        + ~Cell2D()
        + set_siblings(up: Cell2D*, right: Cell2D*, down: Cell2D*, left: Cell2D*): void
        + get_sibling(direction: ActionDirection): Cell2D*
        + get_direction(cell: Cell2D*): ActionDirection
        + set_status(new_stat: CellStatus): void
        + get_status(): CellStatus
        + set_unit(unit: Robot*): void
        + get_unit(): Robot*
        + get_passability(): size_t
        + set_visibility(status: VisibleStatus): void
        + get_visibility(): VisibleStatus
        + get_position(): Position2D
    }

    class Robot {
        - is_dead: bool
        - hp: size_t
        - max_hp: size_t
        - energy: size_t
        - max_energy: size_t
        - attack: size_t
        - exp: size_t
        - level_up_exp: size_t
        - level: size_t
        - speed: size_t
        - team_id: int
        - cell: Cell2D*
        - type: PlayerType
        - level_up(): void
        + Robot()
        + Robot(robot: Robot*)
        + init(team_id: int, max_hp: size_t, max_energy: size_t, attack: size_t, cell: Cell2D*, type: PlayerType, speed: size_t): void
        + team(): int
        + same_team(other: Robot*): bool
        + set_hp(hp: size_t): void
        + set_max_hp(max_hp: size_t): void
        + set_energy(energy: size_t): void
        + set_max_energy(max_energy: size_t): void
        + increase_exp(hp: size_t): void
        + hitted(value: size_t): void
        + get_cell(): Cell2D*
        + move(direction: ActionDirection, speed: size_t = 0): bool
        + act(cell: Cell2D*): bool
        + get_type(): PlayerType
        + heal(value: size_t): bool
        + get_attack(): size_t
        + set_cell(cell: Cell2D*): void
        + set_team(team_id: int): void
    }

    class FogManager {
        - size: MapSize2D
        - cells: FogCell**
        + FogManager()
        + ~FogManager()
        + init(map: Map2D*): void
        + refresh(players: const std::vector<Player*>&): void
        + fog(pos: Position2D, distance: int): void
    }

    class Radar2D {
        + targets(cells: const std::vector<Cell2D*>&, status: CellStatus): std::vector<Cell2D*>
    }

    class Randomizer {
        - gen: std::mt19937
        + get_index(start: int, end: int): size_t
    }

    '' === СВЯЗИ ПРОЕКТА ===
    Level "1" *-- "many" Team
    Level "1" *-- "1" Map2D
    Team "1" *-- "1" FogManager
    Team "1" o-- "many" Player
    Team "1" o-- "many" Factory
    
    Human "1" *-- "1" Robot : управляет одиночным
    Bot "1" *-- "many" Robot : содержит армию
    Bot "1" *-- "1" Radar2D
    Bot "1" *-- "1" Randomizer
    
    Factory "1" o-- "many" Cell2D : занимает структуру ячеек
    Factory "1" o-- "1" Robot : хранит прототип для спавна
    Factory "1" *-- "1" Radar2D
    Factory "1" *-- "1" Randomizer
    
    Map2D "1" *-- "many" Cell2D
    Cell2D "1" o-- "0..1" Robot
}
@enduml


cmake_minimum_required(VERSION 3.12)
project(MyRobotGame CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Рекурсивно собираем все файлы .cpp из папки src и корня
file(GLOB ROOT_SRC "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
file(GLOB_RECURSE SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# 2. Создаем исполняемый файл (теперь включая main.cpp)
add_executable(MyProject ${ROOT_SRC} ${SRC_FILES})

# 3. Указываем пути к заголовочным файлам, чтобы работал #include
target_include_directories(MyProject PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Level
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Level/Map
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Level/Team
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Loggers
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Units
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Visualisation
)
