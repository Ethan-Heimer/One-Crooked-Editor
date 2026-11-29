# One Crooked Editor

Crooked Editor is an educational project, and its designed to embrace breaking things.
The codebase is not the best, but it's slowly improving. If reading it `client/main.cpp` is a good place to start.
I don't want to make things 'perfect' until I have to, meaining a disorganized code-base until it matters

*I DO NOT USE AI TOOLS*

# build

- `./build.sh` for debug build
- `./install.sh` to install on machine

# run

`CrookedEditor file=<file name>`

# Requrements
 - Unix System
 - True color & DEC 2026 Syncronization modes **(Most modern terminals should support this. Alacritty, Ghostty, & ITerm2 are supported)**

looking for [documentation](https://github.com/Ethan-Heimer/One-Crooked-Editor/wiki)?

# Updates!
## 11/28/2026
V0.011 stablizes V0.010 and hardens the editors runtime. Things can unsubscribe from the request bus, and all functions have
the ability to send an error message. A logger is now built in and can be used with the "API::RuntimeLog" request. A few 
concurrency related crashes are also fixed. But, the most important update is the ability to make rudementry *plugins*!

### Plugins
To create a plugin:
 1. run the `getdevheaders.sh` script, or build the project. A directory with the name `crookededitorapi` can be found in the `build` directory with all API headers.
 2. link the `crookededitorapi` dir to whatever project and build syste you are working with
 3. create an entry point by using the function signature `void start(Events::RequestBus&)`. wrap this function in `extern "C"`.
 4. build as a shared library (.so or .dylib) and place that artifact in a `plugins` directory next to the `CrookedEditor` binary. 

More valid plugin directories will be possable in the future, such as `~/.config/crookededitor/plugins`. The capabilities of plugins are 
limited, but will obviously be expanded. The first plugin I will be making is one to simulate *netrw* and will require
parts of the renderer and system manager to be exposed in the API. 

That said, plugins can capture input and log, so thats cool!

### Variable Startup Args
The editor now supports variable startup arguments on launch. Executing `CrookedEditor file="main.cpp" arg1=20 arg2="hello" arg3=false`
will create 4 field in the runtime's config vault:
 - 'file' of type `string` with value 'main.cpp'
 - 'arg1' of type `int` with value 20
 - 'arg2' of type `string` with value 'hello'
 - 'arg3' of type `bool` with value false

`file` is important, as the editor specifically looks for this field to get the file to edit. Plugins can get any field
using the requests for the config vault.

## 11/25/2026 
V0.010 is in main, althought a bit unsable. 

I feel that the main archetectural things are done! But I want to develop a testing harness around the editor to make it more robust

v0.011 will focus on plugins and testing

## 11/23/2026 - Request Driven Archetecture
When coming up with the archetecture for Crooked Editors 'kernal', the most important requirement
for me was that it would be plugin friendly- meaning C++ plugins could interact with it easly. 
After a month of prototypes and redesigns, I've settled on a complete 'request driven' archetecture

### Runtime and Systems

At the base of the editor is the 'runtime' (Ill be renaming files to follow this terminaligy), 
The runtime handles all of the applications resources and terminal settings. On top of the runtime is
the 'system manager'. This, like the name suggests, manages systems

Systems include the renderer, input handler, and the text editor (context) itself. You can think of systems as 
applications that run on top of the runtime.

I assumed that plugins will want a way to intoduce persistent running code into the editor, and 
systems provide a way to do that. Systems can be threaded or invoked from the main thread.

### Requests
Few prototypes gave systems direct refrences to runtime components. This, however, caused 2 main issues:
- Circular dependencies; systems should be able to spawn subsystems, yet to do this they would beed a ref to 
the system manager, a runtime component that depends on the base system interface. A tightly coupled circlur
depenency occurs.
- I'm building systems as if they are a plugin in them selves, im assuming some plugins will want to do some of 
the same work that core systems do (ie- render, get/set config info, etc). This means that plugins would need to 
include lots of core headers to work, which I would like to avoid. I would like plugins to include some core API 
headers and util headers and thats it. 

The solution: request driven archetecture. 

The terminology for request are simple
- *Request*: A command that takes in paramaters and returns somthing back to the caller
- *Event*: A request that takes in paramaters, but does not return back to the caller (returns void)
- *Notification*- An event that does not take in paramaters

Requests are made on a request bus. a *Request* may have only on listener, but many senders, while *Events* and
*Notifications* may have many listners and many senders. This is due to that fact that if a request were
to have multiple listeners, they may disagree on the truth and return different things. But if nothing 
is being sent back to the sender, then that issue doesn't matter. 

Using lots of template magic, requests are statically typed check, meaning no bugs will occur from
typos in a magic string or incorrect parameters.

By using RDA, systems are decoupled from eachother, and the runtime. The editor and renderer can communicate
without knowing they exist, they only need to know that the request type exists. This is great for plugins.

## 10/20/2026 - Double Buffered Ring Buffers
This refactor I've updated the rendering queue to be a double ring buffer.
The old system was a simple queue using mutexs for thread synconization. The 
problem with this is that when the render loop was rendering, the editor loop
has to wait. this just, does not makes sence archetectually? and as the system
grows and more things request rendering commands, the more waiting there is. 

The new buffer fixes this, It decouples producer performance from consumer performence,
and uses atomics so the queues are lock free (not wait free however). 

## 10/2/2026 - Gap buffers of gap buffers
In the most recent commit of V0.010, instead of using a "doubly indexed linked list" gap buffers,
I'm instead using a 'gap buffer of gap buffers' to represent files. 
I've switched for multiple resons:

 - The code around the old way was gross. To be able use itorators to iterate 
 through the buffer, i had to create a class that inherited from 'DILL'. That always 
 gave me a bad code smell.

 - The DILL structure took all the bad parts of LLs and arrays and made an even worse structure.
 They had indexes, so insert was in theory O(N) to update indexes after the insertion, so there
 goes the theoretical benfit of LLs. Jumping to an index in the array was also O(N). 

 - Iterating through the buffer is very crutal to the renderer, and when iterating throught a 
 LL structure, because of pointer chasing and CPU will very often cache miss. Gapbuffers, as they
 are continuous in memory, will not miss as often. The cache line for my M5 mac is 128 bytes.
 the gap buffer is 40 bytes (theres a change I can optimize it), so L1 cache (to my understanding), should cache 3 lines. Thats 3x less cashe misses.
 I understand it kinda crazy to worry about performance to this degree in a text editor, but its fun.

My biggest goal for v0.010 was to make Crooked editor somehow configurable. This and decent archetecure 
would lead the way for LSPs. My next big step towards this is the C++ plugin layer. 

As I mentioned in the last update, I want to also have a scripting layer. I figured that it was going to be Lua,
but I've been messing with the idea of using C# instead. The nice thing is, is that because the scripting engine
will be handled by a C++ plugin, the scripting engine is swappable (maybe even hot-swappable?).

Enabling LSPs is the ultimate goal of this editor. Once I have them I can consider using it full time.

## 09/22/2026 - Kernals & Rings
Its been about a month since the last update, and v0.010 is shaping up to be a 
large restructure of the project. While implementin LPS (a prototype can be found in v0.009), 
I realized that crooked editor needed more structure to implement lsp support properly. There needed
to be a stable, configurable, core that a LSP implementation could depend on to properly support 
the protocalls capability. This got me thinking about how I could archetect this editor into proper layers.

### The Kernal and Rings
Im kinda stealing terms from OS and for this, but it makes the project sound cooler so whatever. 
The 'Kernal' is the core of Crooked Editor. As of right now, it containes the application layer, which 
is responsable for managing resources like threads and subprocesses. It provides mechenisms for these resources 
to be cleaned up gracefully when its time to terminate the program. A configuration layer lives above the app layer, 
and the custom renderer above that. Finaly at the top is the text editor itself, which depends on all layers. 

What is going to make the kernal special however, is the ablility for to start up c++ plugins an a 'ring' 
above it. Ring one, I guess, and this is where features that are not 'core' to a text editor will go. 
Ring one plugins will still be fast, and they will interact with the editors c++ APIS. This is where
the editors LSP API will live, and beacuse there is a strong kernal underneath, I can poperly support
the capabilities of the protocalls.

Above ring one will be ring two, the Lua layer. Because the layer beneth the Lua layer is flexable, so 
will the Lua API. Ill provide some API to add resources to the Lua runtime so that ring one plugins
can be configured in ring two. Some plugins don't need to be fast, and some people dont like to work
in C++. So ring two is where these plugins will live. Honestly, I think of ring one being more for
development plugins and ring two being more for lua plugins

### Whats next 

That being said, I havent started on the rings yet, only the kernal. My goal it to optimize
and clean it up. After the kernal has the capabilities to execute ring one c++ plugins, I want 
to shift my focus a bit, and I'm going to make an improved Json-For-C++ parser. My goal 
is to make a parser that is 100% compile time capable using C++ 26 reflection and 
actually develop it agains the JSON specification. This is an impotant project as this is 
how i'll parse LSP responses.

## 08/12/2026 - Rendering
I hate NCurses. I've never had a good time using it and it just feels so clunky. So I got rid of it and opted to do all the terminal
shinanigans myself. v0.008 removes Ncurses as a dependancy and uses a new custom solution for this project. With that, this editor is no
longer capatable with Windows as I use the unix standard library to communicate to the terminal. On top of that, the editor needs to be ran with
a terminal that supports *true colors* and *DEC 2026* Synchronized output escape sequences. I've made a requierments section above, and maybe one 
day i'll tackle making the editor supported on more platforms.

## Librenderer
anyway, renering. Ive created a rendering lib that handles takes in rendering comands that update a frame buffer. The frame buffer is a `TUITexture`
that, for now, holds just a character per pixel but will soon also hold forground colors, background colors, and font information per pixel.
The renderer renders the differences between the last frame buffer and the current frame buffer. Render commands are used to interface with the renderer,
and the client can implement its own commands. This will be better fleshed out when implementing LSPs and figuring out the graphical capibilites i need
to get that looking fine.

I've fleshed out the scrolling behavior of the editor as well, and it should fell familiar ot vim.

## Features
I didn't neglect to add new features this time:

[Normal Mode]
 - `o` - adds new line and enters insert mode
 - `J` - jump down 10 lines
 - `K` - jump up 10 lines

[Insert Mode]
 - `CTRL + j` - move cursor down
 - `CTRL + k` - move cursor up
 - `CTRL + h` - move cursor left
 - `CTRL + l` - move cursor right

## Future Steps
I want to work on LSP support. I don't think its going to be the worst but alot in the code base will change, which is good!
Thats been the point of this project. 

## 08/5/2026 - multithreading
v0.007 adds multithreading, runtime diagnostics, and memory leak detection. This update, while not adding new editor features,
will be the foundation to a bigger rendering update.

Crooked Editor is now also multithreaded! main.cpp got even more messy but 
hopefully v0.008 will clean it up. Crooked editor contains an IO thread and an Editor thread. Ncurses is not a thread safe library, 
and becuse im using it for IO, instead of a deticated rendering thread i have to use a general IO thread. we'll see if this holds up.

Crooked Editor now is built with gcc's address sanitizer to detect memory leaks when built in debug mode. the `build.sh` script will
build Crooked Editor in debug mode, `install.sh` will not.

## 08/4/2026 - undo/redo
I pushed all of the updates into v0.006... whoops. thats alright as v0.006 was very broken to begin with
BUT, Crooked editor has never worked better! v0.006(.2, i guess) Introduces Undo and Redo. But before I talk about
that, I want to hightlight what 'libeditor' is, keywords found inside the library.

### Libeditor concepts
One Crooked Editor uses libeditor to better handle SOC. libeditor provides the general concept behind what a *Model* 
editor should do, and gives the client interfaces and contracts to implement apon that. libeditor does not provide default
implementations for its concepts as it shouldn't do the clients job, it should just tell the client how
to get the job done. libeditor contains the following concepts for the client to expand apon:

 - states [modes]
 - actions
 - mutators
 - editables [files, documents, buffers...]

States are simple, they are simply the possable modes that the editor can be in. Crooked Editor implements a 'Normal' mode and a Insert Mode.
Actions are instructions that execute on key presses. These usually take the form of lambdas but if an object overrides the () operator it can
be an action. libeditor defines a tree structure for each state that handles executing keyboard shortcuts.
'Mutators' is the concept that text can only be edited through some object that understand how to do an initial mutation, how to
undo that mutation, and how to redo a mutation. this ensures that every edit is undoable, as well as customizable. All mutations are tracked
throughout the editors uptime, and can be undid and redid. editable materials are immutable outside of mutators. 
editables are more self explanitary, these files, buffers, whatever that the editor can edit. The client implements possable editables,
and provieds the implementation on how to load and save an editable, and how to edit and navigate it.

### features

anyway, new features:

 - u to undo in normal mode
 - r to redo in normal mode

undo undoes the entire edit made in insert mode.

### removed features
 - o, i just have to add a mutator for this and itll come back eventually.

### whats in the future?
v0.007 will focus on miltithreaded rendering.

## 07/28/2026 - libeditor 2 and breaking things
v0.006 is yet another archetectural update, but i finally feel like its at a place i like. v0.007 will be a feature update.
v0.006 also breaks the rendering loop and things to not look as good as they did in v0.005. use v0.005 if you actually would
like to edit text with this editor for now :).

## 07/15/2026 - libeditor
v0.005 is a huge archetectural update, and lays the foundations for undo/redo and complex keybindings.
I've intrduced a new internal library called **libeditor** in this version. libeditors job is to provide an 
abstraction and interface over text editing, and will be improved in future versions. Long term, I would like libeditor
to be designed well enough to where it could be used as a general purpose text editing library so other text 
editors can build off of it as well (this is good library design anyway so...). Currently, libeditor is NOT that, so 
v0.006 will hopefully improve it. As libeditor will change a lot from this update to v0.006, I'll save the new features it brings
for that update log.

## New Commands
[Normal Mode]
 - o to insert a new line and go into insert mode in one command
 - :w to save
 - :q to quit
 - :wq to save and quit

you might notice that im emulating vim keybings- this will not be perminate. I plan to embed a scripting language to allow for 
user configable keybindings.

## 06/23/2026 - Dependency Injection
v0.004 Doesn't offer any new features, it instead focuses on archetecture changes. 
v0.003 Had some underlying issues with how relationships between objects were represented,
and contained circular dependencies in key parts of the program. I want to implement the 
command pattern in v0.005, and before I can do that I needed a better feel of how objects will get
their depenancies. 

you'll notice a lot of factories in main.cpp. In the case where an object needs to create its own
dependancy and it cant be injected, a factory interface is provided.

The code isn't perfect and I can think of a few ways to Improve it during v0.005, but its good enough
to be able to implement the comman pattern for undo and redo operations.

## 06/23/2026 - A Modal Editor

v0.003 Transforms Crooked Editor into a modal editor!

## New Modes:
 - Normal Mode
 - Insert Mode

Press I to enter *Insert* mode and ESC to enter *Normal Mode*

*Normal Mode* is the default mode, and like vim, you can use it to position the cursor around the editor.
*Insert Mode* allows you to edit text in the editor.

## New Commands [Normal Mode]
 - H, J, K, L to move the cursor around the editor
 - I to enter *Insert Mode*

## New Commands [Insert Mode]
 - ESC to enter *Normal Mode*
 - Tab inserts 4 spaces at the current position

## Known Bugs
 - Unrecongized keys can pollute the file with patterns like '^E'

## 06/14/2026 - Initial Changes!

v0.002 Fixes some basic visual bugs. aside form a case where the position of the cursor is outside
the bounds of the screen (which shoudn't happen), the cursor will not desync. 

Line numbers have been added, and to do so (as well as fix the desync bug), I've made the doubly-linked-list 
that represents the lines of text assign indexes to nodes. This may mean that this linked list structure is 
worse performing that just using a dynamic array (due to pointer chasing and arrays having better traversal. Insertion and deletion might be faster depending on CPU
optimizations too), however i'll worry about it if performance starts to tank.

Other bugs fixed to make the editor's 'ui' work better- as well as a slight performance tweak for rendering documents.

### New Commands
- `ctrl+w` - save (no longer quits)
- `ctrl+x` - quit

## 06/14/2026 - Initial Commit!

To get this project going, my goal was to develop a 'Minimal viable project' to that I could start iterating. 
At this stage, the editor works!... with very little features in place. 

Use the arrow keys to move around the editor.
Use ctrl+w to save.
Thats about all! 

A file - or document - at this stage is represented by a doubly-linked-list of gap-buffers to optimize for insertion operations.
Each line is its own node in this linked list, and is also its own gap buffer.

The goal for the next 'phase' of this project is to turn it into a modal editor.

### Known bugs
 - The cursor can 'desync' from its real position in the editor, meaning the visual cursor may be in one place but the physical place is in another. 
