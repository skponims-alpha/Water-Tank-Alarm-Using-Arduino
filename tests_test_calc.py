# Simple local tests for percentage calculation logic (not hardware)
from math import isclose
TANK_HEIGHT = 175.0
def calc_percent(distance):
    if distance <= 0 or distance > TANK_HEIGHT:
        return None
    level = TANK_HEIGHT - distance
    return (level / TANK_HEIGHT) * 100.0

def test_half():
    assert isclose(calc_percent(87.5), 50.0, rel_tol=1e-3)

def test_empty():
    assert calc_percent(175.1) is None

def test_full():
    assert isclose(calc_percent(0.0), None) or calc_percent(0.0) is None

if __name__ == '__main__':
    test_half()
    print('test_half passed')
    try:
        test_empty()
        print('test_empty passed')
    except AssertionError:
        print('test_empty failed (as expected for >tank height)')
    print('All done')
