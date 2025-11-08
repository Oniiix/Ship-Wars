import os
import unreal
from PySide6.QtWidgets import *
from PySide6.QtCore import *

class ini_modifier(QWidget) :
    
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Ini Modifier")
        self.draw_ui()
        self.bind_ui()
        
    def draw_ui(self) :
        self.setMinimumWidth(650)
        self.layout = QHBoxLayout(self)
        self.steam_btn = QPushButton("Switch to Steam")
        self.lan_btn = QPushButton("Switch to LAN")
        self.layout.addWidget(self.steam_btn)
        self.layout.addWidget(self.lan_btn)
    
    def bind_ui(self) :
        self.steam_btn.clicked.connect(self.switch_to_steam)
        self.lan_btn.clicked.connect(self.switch_to_lan)
    
    def switch_to_steam(self) :
        config_path = unreal.Paths.project_config_dir() + "DefaultEngine.ini"
        ini = open(config_path,"r")
        content = ini.read()
        content = content.replace("DefaultPlatformService=NULL","DefaultPlatformService=Steam")
        content = content.replace("bEnabled=false","bEnabled=true")
        ini = open(config_path,"w")
        ini.write(content)
    
    def switch_to_lan(self) :
        config_path = unreal.Paths.project_config_dir() + "DefaultEngine.ini"
        ini = open(config_path,"r")
        content = ini.read()
        content = content.replace("DefaultPlatformService=Steam","DefaultPlatformService=NULL")
        content = content.replace("bEnabled=true","bEnabled=false")
        ini = open(config_path,"w")
        ini.write(content)



main = None
if not QApplication.instance():
    main = QApplication()
else :
    main = QApplication.instance()

start = ini_modifier()
start.show()