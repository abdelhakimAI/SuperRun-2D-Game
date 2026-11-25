# SuperRun – UML Class Diagram

This is the implementation-oriented class model for the auto-runner described in GDD v1.0 and the four-member development plan. It is intentionally different from the early platformer-only sketch: the player is controlled separately from world `GameObject` instances, and the world scrolls while the player remains near a stable screen X.

GitHub renders the Mermaid diagram below. The editable source is [`class-diagram.mmd`](class-diagram.mmd).

```mermaid
classDiagram
    direction TB

    class Game {
        -GameState state
        -RunData runData
        -GameConfig config
        -Player player
        -RunSpeedController speedController
        -LevelManager levelManager
        -CollisionManager collisionManager
        -UIManager uiManager
        -AudioManager audioManager
        +startNewRun()
        +update(float dt)
        +handleEvent(CollisionEvent event)
        +pause()
        +resume()
        +loadNextLevel()
        +setState(GameState state)
    }

    class GameState {
        <<enumeration>>
        Welcome
        Playing
        Paused
        LevelComplete
        GameOver
        Victory
    }

    class RunData {
        +int lives
        +int score
        +int currentLevel
        +set~string~ collectedCoinIds
        +resetRun()
        +addScore(int points)
        +loseLife()
        +rememberCoin(string id)
    }

    class GameConfig {
        +unsigned int windowWidth
        +unsigned int windowHeight
        +float startSpeed
        +float acceleration
        +float maxSpeed
        +float jumpStrength
        +float gravity
        +float slideDuration
        +float protectionDuration
        +int coinValue
        +int initialLives
    }

    class InputState {
        +bool jumpPressed
        +bool slidePressed
        +bool pausePressed
        +bool confirmPressed
        +bool backPressed
    }

    class Player {
        -Vector2f position
        -Vector2f velocity
        -bool grounded
        -bool sliding
        -bool protected
        -float slideTimer
        -float protectionTimer
        +update(float dt, InputState input)
        +draw(RenderTarget target)
        +getBounds()
        +isGrounded()
        +isDescending()
        +isSliding()
        +isProtected()
        +landOn(float y)
        +stompBounce()
        +respawn(Vector2f spawn)
        +resetForLevel(GameConfig config)
    }

    class RunSpeedController {
        -float currentSpeed
        -float startSpeed
        -float acceleration
        -float maxSpeed
        +update(float dt)
        +getCurrentSpeed()
        +resetForLevel(GameConfig config)
    }

    class GameObject {
        <<abstract>>
        #string id
        #ObjectType type
        #FloatRect bounds
        #bool active
        +getId()
        +getType()
        +getBounds()
        +isActive()
        +setActive(bool active)
        +update(float dt)*
        +draw(RenderTarget target)*
        +reset()*
    }

    class ObjectType {
        <<enumeration>>
        Platform
        Enemy
        Coin
        Hazard
        LowObstacle
        Exit
    }

    class Platform {
        -bool solid
        +update(float dt)
        +draw(RenderTarget target)
        +reset()
        +isSolid()
    }

    class Enemy {
        -float leftBoundary
        -float rightBoundary
        -float patrolSpeed
        -int direction
        -bool defeated
        +update(float dt)
        +draw(RenderTarget target)
        +reset()
        +defeat()
    }

    class Coin {
        -int value
        +update(float dt)
        +draw(RenderTarget target)
        +reset()
        +getValue()
    }

    class Hazard {
        -int damage
        +update(float dt)
        +draw(RenderTarget target)
        +reset()
    }

    class LowObstacle {
        +update(float dt)
        +draw(RenderTarget target)
        +reset()
    }

    class Exit {
        +update(float dt)
        +draw(RenderTarget target)
        +reset()
    }

    class CollisionManager {
        +checkPlayerCollisions(Player player, GameObject objects, float levelBottom)
        +detectStomp(Player player, Enemy enemy)
        +detectLanding(Player player, Platform platform)
    }

    class CollisionEvent {
        <<enumeration>>
        CoinCollected
        EnemyStomped
        PlayerDamaged
        ExitReached
    }

    class Level {
        -int levelNumber
        -float scrollOffset
        -Vector2f spawnPoint
        -float levelBottom
        -vector~GameObject~ objects
        -Background background
        +load(LevelData data, RunData runData)
        +update(float dt, float worldSpeed)
        +draw(RenderTarget target)
        +getObjects()
        +getSpawnPoint()
        +resetAfterDeath(RunData runData)
    }

    class LevelManager {
        -Level currentLevel
        +loadLevel(int levelNumber, RunData runData)
        +loadNextLevel(RunData runData)
        +resetCurrentLevel(RunData runData)
        +getCurrentLevel()
        +isFinalLevel()
    }

    class LevelData {
        +int levelNumber
        +string levelName
        +string country
        +string landmark
        +Vector2f spawnPoint
        +vector~ObjectPlacement~ placements
        +float levelLength
        +float levelBottom
    }

    class ObjectPlacement {
        +string objectId
        +ObjectType type
        +Vector2f worldPosition
        +Vector2f size
    }

    class Background {
        -Texture backgroundTexture
        -float parallaxFactor
        +load(string assetPath)
        +update(float dt, float worldSpeed)
        +draw(RenderTarget target)
    }

    class UIManager {
        +drawWelcome(GameConfig config)
        +drawHUD(RunData data)
        +drawPause()
        +drawLevelComplete(RunData data)
        +drawGameOver(RunData data)
        +drawVictory(RunData data)
        +handleMenuInput(InputState input)
    }

    class AudioManager {
        +playJump()
        +playCoin()
        +playStomp()
        +playDamage()
        +playButton()
        +playLevelComplete()
        +playVictory()
        +playGameOver()
    }

    Game *-- RunData : owns run state
    Game *-- GameConfig : owns settings
    Game *-- Player : controls
    Game *-- RunSpeedController : updates speed
    Game *-- LevelManager : controls levels
    Game *-- CollisionManager : requests checks
    Game *-- UIManager : displays screens
    Game *-- AudioManager : triggers sounds
    Game --> GameState : uses
    Game --> InputState : reads
    Game --> CollisionEvent : handles

    Platform --|> GameObject
    Enemy --|> GameObject
    Coin --|> GameObject
    Hazard --|> GameObject
    LowObstacle --|> GameObject
    Exit --|> GameObject
    GameObject --> ObjectType : has type

    LevelManager *-- Level : manages current level
    Level --> LevelData : loads layout from
    LevelData *-- "0..*" ObjectPlacement : defines placements
    Level *-- Background : displays
    Level *-- "0..*" GameObject : contains
    LevelManager ..> RunData : preserves collected coin IDs
    RunSpeedController ..> GameConfig : reads tuning values
    Game ..> RunSpeedController : reads current speed
    Game ..> LevelManager : passes world speed and lifecycle commands
    Player ..> InputState : responds to
    Player ..> GameConfig : reads movement values
    CollisionManager ..> Player : checks
    CollisionManager ..> GameObject : checks bounds
    CollisionManager ..> CollisionEvent : produces
    UIManager ..> GameState : displays
    UIManager ..> RunData : displays
    AudioManager ..> CollisionEvent : responds to game events
```

## Ownership by module

- **Member 1:** `Player`, `RunSpeedController`.
- **Member 2:** `GameObject`, `ObjectType`, `Platform`, `Enemy`, `Coin`, `Hazard`, `LowObstacle`, `Exit`, `CollisionManager`, `CollisionEvent`.
- **Member 3:** `Level`, `LevelManager`, `LevelData`, `ObjectPlacement`, `Background`.
- **Member 4:** `Game`, `GameState`, `RunData`, `GameConfig`, `InputState`, `UIManager`, `AudioManager`, `main.cpp`, build/integration.

## Important modelling decisions

1. `Player` is separate from the `GameObject` collection in this baseline. `CollisionManager` receives the player and the current level's active objects explicitly.
2. `GameObject` is the base for objects placed in the scrolling world: platforms, enemies, coins, hazards, low obstacles and exits.
3. `RunData` is the single source of truth for lives, score, current level and collected coin IDs.
4. `Level` stores world coordinates and owns one `scrollOffset`. Convert to screen coordinates once: `screenX = worldX - scrollOffset`.
5. Background landmarks are visual only and do not participate in collision checks.
6. Collision processing produces events. `Game` applies events to `RunData`, player respawn and game-state transitions.
7. The diagram describes responsibilities and dependencies. Exact C++ method signatures may be refined by team agreement before implementation.
