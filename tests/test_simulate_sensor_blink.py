import os
import sys
import glob
from unittest import mock

import simulate_sensor_blink as ssb


def test_gateway_suppressed_no_output_and_no_log(capsys):
    logger = mock.Mock()
    ssb.gateway_notify(1, 1000, suppress=True, logger=logger)
    captured = capsys.readouterr()
    assert captured.out == ""
    logger.info.assert_not_called()


def test_mark_blink_outputs(capsys):
    # Test ON
    ssb.mark(1)
    out1 = capsys.readouterr().out
    assert "ON" in out1
    # Test OFF
    ssb.mark(0)
    out2 = capsys.readouterr().out
    assert "OFF" in out2


def test_main_generates_alerts_and_logs(tmp_path, capsys, monkeypatch):
    # Prepare logs dir and record existing files
    logs_dir = os.path.join(os.path.dirname(ssb.__file__), 'logs')
    os.makedirs(logs_dir, exist_ok=True)
    before = set(glob.glob(os.path.join(logs_dir, 'sensor_*.log')))

    # Speed up test by removing sleep
    monkeypatch.setattr(ssb, 'interval', 0)

    # Run main with sequence that will trigger alerts and with --no-gateway and --log
    monkeypatch.setattr(sys, 'argv', ['simulate_sensor_blink.py',
                                      '--sensor', '1',
                                      '--threshold', '380',
                                      '--iterations', '3',
                                      '--sequence', '300', '400', '600',
                                      '--no-gateway', '--log'])

    ssb.main()

    captured = capsys.readouterr()
    # Alerts printed
    assert '!!! ALERT !!!' in captured.out
    # Gateway prints suppressed
    assert 'Gateway:' not in captured.out

    # Find the new log file created
    after = set(glob.glob(os.path.join(logs_dir, 'sensor_*.log')))
    new_files = after - before
    assert len(new_files) >= 1
    newest = max(new_files, key=os.path.getmtime)
    contents = open(newest, 'r', encoding='utf-8').read()
    assert 'WARNING - ALERT' in contents


def test_interval_flag(monkeypatch):
    calls = []

    def fake_sleep(sec):
        calls.append(sec)

    # Replace time.sleep used by the module
    monkeypatch.setattr('time.sleep', fake_sleep)

    # Run main with a small interval and 3 iterations with two alerts expected
    monkeypatch.setattr(sys, 'argv', ['simulate_sensor_blink.py',
                                      '--sensor', '1',
                                      '--threshold', '380',
                                      '--iterations', '3',
                                      '--sequence', '300', '400', '600',
                                      '--interval', '0.01'])

    ssb.main()

    # For sequence [300,400,600] and interval 0.01, expected time.sleep calls:
    # step1 (no alert): sleep(interval)
    # step2 (alert): sleep(0.5) [blink], sleep(interval)
    # step3 (alert): sleep(0.5) [blink], sleep(interval)
    assert calls == [0.01, 0.5, 0.01, 0.5, 0.01]
