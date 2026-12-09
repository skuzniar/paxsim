import os
import argparse
import traceback

from theapp import TheApp

def main(tests, stage, interactive):
    try:
        theapp = TheApp('DasApp', tests, stage)
        theapp.run(interactive)
    except Exception as e:
        print(f"DasApp - Exception occured: {e} {traceback.format_exc()}")

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='Das App')
    parser.add_argument('-t', '--tests', type=str, default='.', help='Root directory containing test suites')
    parser.add_argument('-s', '--stage', type=str, default='.', help='Staging directory containing executables')
    parser.add_argument('-i', '--interactive', help='Interactive mode', action='store_true')
    args = parser.parse_args()
    print(f"Tests: {args.tests} Stage: {args.stage} Interactive: {args.interactive}")
    main(args.tests, args.stage, args.interactive)

