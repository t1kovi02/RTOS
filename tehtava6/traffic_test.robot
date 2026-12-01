*** Settings ***
Library           Process

*** Variables ***
${PORT}           COM4
${BAUDRATE}       115200
${TIMEOUT}        2
${WAIT_S}         0.5

*** Test Cases ***
Oikea aikamerkkijono
    ${resp}=    Send Serial Command    000120X
    Should Contain    ${resp}    80X

Virheellinen sekuntiarvo
    ${resp}=    Send Serial Command    001667X
    Should Contain    ${resp}    -3X

*** Keywords ***
Send Serial Command
    [Arguments]    ${cmd}
    ${code}=    Catenate    SEPARATOR=;
    ...    import serial, time
    ...    s = serial.Serial('${PORT}', ${BAUDRATE}, timeout=${TIMEOUT})
    ...    s.reset_input_buffer()
    ...    s.write(b'${cmd}')
    ...    time.sleep(${WAIT_S})
    ...    data = s.read(s.in_waiting or 128)
    ...    print(data.decode('ascii', errors='replace'))
    ...    s.close()
    ${res}=    Run Process    py    -3.12    -c    ${code}
    Should Be Equal As Integers    ${res.rc}    0    msg=Sarjaporttikomento epäonnistui: ${res.stderr}
    RETURN    ${res.stdout}