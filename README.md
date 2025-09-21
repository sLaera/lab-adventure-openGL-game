# Lab Adventure

**Lab Adventure** is a 3D endless runner game implemented in C++ using OpenGL.  
The project is structured around a custom framework that manages game states, asset loading, object behaviors, and rendering.  
The player controls a character running through an endless environment, avoiding obstacles and collecting items to survive as long as possible.


## 🎮 Gameplay

- **Movement**: Use the keys **A** and **D** to move the player left and right.  
- **Obstacles**: Avoid obstacles that appear in the scene.  
- **Hourglasses**: Collect hourglasses to gain a time boost.  
- **Potions**: Use the mouse to pick up potions and collect extra lives.  
- **Goal**: Survive as long as possible while avoiding obstacles.



## 🛠️ Used libraries

- 3D graphics with **OpenGL** and **GLUT**  
- **Assimp** for loading 3D models  
- **DevIL (IL/ILU)** for texture management  
- **irrKlang** for audio playback  
- **ImGui** integration for debugging and parameter tuning  



## 📂 Project Structure

```

CatLabAdventure/
│
├── CatLabAdventure/
│   ├── Classes/       # Framework classes (Framework, Game, LevelManager, Object, Utils, Loader...)
│   ├── Game/          # Game-specific logic (CatLabGame.cpp)
│   ├── Levels/        # Level implementations
│   ├── Objects/       # Object implementations
│   ├── models/        # 3D models used in the game
│   └── ...            # External libraries

```

---

## 🚀 Getting Started

### Requirements
- **Windows** (Visual Studio project)  
- **OpenGL / GLUT**  
- **Assimp**  
- **DevIL**  
- **irrKlang**  
- **ImGui** (included in project)

### Prebuilt
in the EXE zip there is the compiled game

### Build Instructions
1. Open the solution in **Visual Studio**.  
2. Ensure the required libraries are installed and properly linked:  
   - `GLUT`
   - `Assimp`
   - `DevIL`
   - `irrKlang`
3. Copy the model folder in the build folder 
4. Build and run the project from Visual Studio.  



## 🧩 Extending the Framework

The framework is designed to be easily extendable.  
Here are some examples from the current implementation:

### 1. Creating a Custom Game

The `CatLabGame` class extends `Game`, defines assets, and initializes levels:

```cpp
//add the list of 3d models used in the game
CatLabgame::CatLabgame() : Game({
    {"player", new Loader("models\\player", "player.obj")},
}) {
    // Empty constructor body
}

void CatLabgame::init() {
    Game::init();
    //Now add the global game logic
    gravity = -90;
    gameSpeed = 60;
    maxLives = 3;

    level = new ExampleLevel();
    startLevel = new StartLevel();
    deadLevel = new DeadLevel();
    currentLevel = startLevel;

    lvl = start;
    currentLevel->init();
}

void CatLabgame::render() {
    Game::render();
    currentLevel->render();
    //render game logic
}

````

This game class sets **assets**, **levels**, and global **game parameters**.


### 2. Defining a Custom Object

The `Suzanne` object derives from `Object` and implements object behaviors logic

```cpp
void Suzanne::render(int externalParam, float scale) {
    if (externalParam == 0) {
        //do something then render
        glPushMatrix();
        glTranslatef(2.f, 0.f, 0.f);
        glRotatef(angle, 0.f, 1.f, 0.f);
        glTranslatef(-100.f, 0.f, 0.f);
        Object::render_all(scale);
        glPopMatrix();
    } else if (externalParam == 1) {
        Object::render_node(0, scale);//render a single node of the 3d object
    } else {
        glPushMatrix();
        glTranslatef(-8.f, 0.f, 0.f);
        glRotatef(angle, 0.f, 1.f, 0.f);
        Object::render_all(scale);
        glPopMatrix();
    }

    GLint time = glutGet(GLUT_ELAPSED_TIME);
    angle += 0.05f * (time - prev_time);
    prev_time = time;
}
```

This shows how you can animate imported 3D models with OpenGL transformations.



### 3. Implementing a Level

The `ExampleLevel` class extends `LevelManager` and defines how objects are initialized and rendered:

```cpp
ExampleLevel::ExampleLevel() {
    // 1. select the 3d models of the objects in the level
    const auto l = game->assetList["player"];
    // 2. create the object behaviors and define the object 3d model
    suzanne = new Suzanne(l);
    suzanne2 = new Suzanne(l, 1); //this will select the 1th node in 3d model structure
}

void ExampleLevel::init() {
    //init logic
    suzanne->init();
    suzanne2->init();
}

void ExampleLevel::render() {
    //render logic
    float scale = 0.1f;
    glScalef(scale, scale, scale);

    suzanne->render(2, 0.5f);
    suzanne->render(1, 1.0f);
    suzanne2->render(0, 1.0f);
}
```

This level uses multiple instances of the `Suzanne` object with different transformations.

## 📸 Screenshots

Here are some example screenshots of the game:


| Gameplay | Debug Interface |
|----------|-----------------|
| ![gameplay]({D1BD0ECF-9AA5-49A2-8F2B-C2E1A8C88BA0}.png) | ![alt text]({D9690CEC-22AE-495B-A67B-8D52FE0EABDF}.png) |


---

## 🎵 Credits

- **GLUT** – OpenGL Utility Toolkit  
- **Assimp** – Open Asset Import Library  
- **DevIL** – Developer’s Image Library  
- **irrKlang** – Sound engine  
- **ImGui** – Immediate Mode GUI  