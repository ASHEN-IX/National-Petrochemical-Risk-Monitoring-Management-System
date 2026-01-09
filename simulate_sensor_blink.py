#!/usr/bin/env python3
import time
import sys
import itertools
import argparse
import logging
from datetime import datetime
import os

try:
    from colorama import Fore, Style, init as colorama_init
    colorama_init()
    RED = Fore.RED
    GREEN = Fore.GREEN
    YELLOW = Fore.YELLOW
    RESET = Style.RESET_ALL
except Exception:
    RED = "\u001b[31m"
    GREEN = "\u001b[32m"
    YELLOW = "\u001b[33m"
    RESET = "\u001b[0m"

# Configuration (defaults — overridable via CLI)
capteur_id = 1
threshold = 380
iterations = 5
interval = 0.5

# Deterministic sequence for reproducible simulation
# Use "X" to represent inactive sensor
_sequence = [300, 400, 600, "X", 700]

# Sequence iterator will be initialized in main() (to allow CLI override)
_seq_iter = None

def sensor_read(sensor_id):
    """Return next simulated sensor reading."""
    return next(_seq_iter)

_led_state = 0

def mark(state):
    """Simulate LED mark: 1 = ON (red), 0 = OFF (green)."""
    global _led_state
    _led_state = int(bool(state))
    if _led_state:
        msg = f"[LED] {RED}ON{RESET}"
    else:
        msg = f"[LED] {GREEN}OFF{RESET}"
    # Overwrite previous line for simple blinking effect
    sys.stdout.write(msg + "\r")
    sys.stdout.flush()

def gateway_notify(sensor_id, value, suppress=False, logger=None):
    # If suppression requested, do not print or write any gateway-specific logs
    if suppress:
        return
    msg = f"Gateway: {YELLOW}ALERT{RESET} received from sensor {sensor_id} -> {value}"
    print("\n" + msg)
    if logger:
        logger.info("ALERT from sensor %s -> %s", sensor_id, value)

def setup_logging(sensor_id):
    """Configure logging to file logs/sensor_<id>_<timestamp>.log and return logger."""
    logs_dir = os.path.join(os.path.dirname(__file__), 'logs')
    try:
        os.makedirs(logs_dir, exist_ok=True)
    except Exception:
        logs_dir = os.getcwd()

    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S')
    fname = os.path.join(logs_dir, f'sensor_{sensor_id}_{timestamp}.log')

    logger = logging.getLogger(f'sensor_{sensor_id}')
    logger.setLevel(logging.INFO)

    # Avoid adding multiple handlers if called multiple times
    if not logger.handlers:
        fh = logging.FileHandler(fname)
        fh.setLevel(logging.INFO)
        fmt = logging.Formatter('%(asctime)s - %(levelname)s - %(message)s')
        fh.setFormatter(fmt)
        logger.addHandler(fh)

        sh = logging.StreamHandler(sys.stdout)
        sh.setLevel(logging.INFO)
        sh.setFormatter(fmt)
        logger.addHandler(sh)

    logger.info('Logging started to %s', fname)
    return logger


def main():
    parser = argparse.ArgumentParser(description='Simulate sensor blinking and alerts (no topology changes)')
    parser.add_argument('--sensor', '-s', type=int, default=capteur_id, help='Sensor id to simulate')
    parser.add_argument('--threshold', '-t', type=float, default=threshold, help='Alert threshold')
    parser.add_argument('--iterations', '-n', type=int, default=iterations, help='Number of simulation steps')
    parser.add_argument('--sequence', nargs='+', help='Sequence values, e.g. --sequence 300 400 600 X 700')
    parser.add_argument('--log', action='store_true', help='Enable timestamped log file in logs/')
    parser.add_argument('--no-gateway', action='store_true', help='Suppress gateway notify prints')
    parser.add_argument('--interval', type=float, default=interval, help='Pause (seconds) between steps')
    args = parser.parse_args()

    # Apply CLI overrides
    sensor = args.sensor
    thresh = args.threshold
    iters = args.iterations
    sleep_interval = args.interval

    # Prepare sequence
    if args.sequence:
        seq = []
        for v in args.sequence:
            if v.upper() == 'X':
                seq.append('X')
            else:
                try:
                    num = float(v)
                    if num.is_integer():
                        num = int(num)
                    seq.append(num)
                except Exception:
                    seq.append(v)
    else:
        seq = _sequence

    # Initialize sequence iterator
    global _seq_iter
    _seq_iter = itertools.cycle(seq)

    # Setup logging if requested
    logger = None
    if args.log:
        logger = setup_logging(sensor)

    print('Simulation: sensor blink + alert display (no topology changes)')
    if logger:
        logger.info('Simulation start for sensor %s', sensor)

    for t in range(iters):
        print(f"\n--- Simulation Step {t+1} ---")
        val = sensor_read(sensor)

        if val != 'X':
            print(f"Capteur {sensor} = {val}")
            if logger:
                logger.info('Capteur %s = %s', sensor, val)
            try:
                numeric = float(val)
            except Exception:
                numeric = None

            if numeric is not None and numeric > thresh:
                print(f"{RED}!!! ALERT !!!{RESET} Capteur {sensor} = {val} --> SINK")
                if logger:
                    logger.warning('ALERT Capteur %s = %s', sensor, val)
                gateway_notify(sensor, val, suppress=args.no_gateway, logger=logger)
                # Simulate blinking: on, wait, off
                mark(1)
                time.sleep(0.5)
                mark(0)
                # ensure line break after overwrite
                print()
            else:
                mark(0)
                print()
        else:
            print(f"Capteur {sensor} inactif")
            if logger:
                logger.info('Capteur %s inactif', sensor)
            mark(0)
            print()

        # Sleep for configured interval between steps
        time.sleep(sleep_interval)

    print("\nSimulation finished.")
    if logger:
        logger.info('Simulation finished for sensor %s', sensor)

if __name__ == '__main__':
    main()
