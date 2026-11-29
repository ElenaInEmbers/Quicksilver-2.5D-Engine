Let's do an overview of this project, so I can understand what I'll need to implement before moving on to actual development.

Quicksilver Engine:
    Renderer:
    I want the renderer to work effectively by "layering" scenes on top of one another. There's a scene for the GUI, for the world, and each scene has a different enum "type," which determines how rendering is done inside the scene.
        Layer Types:
            Sprite
                For GUIs and other 2d things
            Panorama
                Panoramas should have depth and a sense of scale, so that characters and other 2D objects can be rendered in 
                    AUTOMATIC DEPTH-MAP GENERATOR
                        I'd like to use generative AI to make a depthmap from a hand-drawn panorama. 
            Geometry
                I was initially reluctant to add 3D capabilities to my engine, but I still might need them for overworld map rendering. This would be comparatively a very basic renderer, but is still necessary.
            Isometric
                For overworld exploration

    Audio Engine:
    The audio engine should be highly capable and able to align to events in the game world, but I've not done audio programming yet, so I don't know the specifics of how this would be implemented.

    Visual Game Editor:
    I want there to be a convenient tool that allows me to edit scenes, animations, and dialogue.

    JSON Loading:
    Scenes, sounds, and dialogue should be loaded as assets into the engine, with JSON files providing relevant metadata. These JSON files will be able to be edited with the Visual Game Editor.