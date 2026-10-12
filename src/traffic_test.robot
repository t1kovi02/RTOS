*** Settings ***
Library    SerialLibrary

*** Test Cases ***
Traffic Light Control Test
    Add Port    COM6    baudrate=115200    timeout=2
    Write Data    000012${\n}
    Sleep    1s
    Close Port