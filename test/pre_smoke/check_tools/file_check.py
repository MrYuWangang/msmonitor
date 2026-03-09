# Copyright 2024 Huawei Technologies Co., Ltd
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
# ============================================================================
import os
import re
import csv
import json
from check_tools.db_check import DBManager
import pandas as pd
from bs4 import BeautifulSoup

class FileChecker:
    @classmethod
    def check_file_exists(cls, file_path: str) -> None:
        """
        Check if a file whether exist.

        Args:
            file_path (str): file path to check.
        """
        assert os.path.exists(file_path) and os.path.isfile(file_path), f"The {file_path} does not exist"

    @classmethod
    def check_csv_headers(cls, csv_path: str, headers: list) -> None:
        """
        Check if the headers of a CSV file match the given headers list.

        Args:
            csv_path (str): Path to the CSV file.
            headers (list): List of expected headers.

        Example:
            To verify that a CSV file contains the headers "Op Name" and "Op Type", you can call the method like this:
            FileChecker.check_csv_headers(csv_path, ["Op Name", "Op Type"])
        """
        try:
            cls.check_file_exists(csv_path)
            with open(csv_path, newline='', encoding='utf-8') as csvfile:
                reader = csv.reader(csvfile)
                first_row = next(reader)  # Get the first row
                csv_headers_set = set(first_row)
                expected_headers_set = set(headers)
                assert expected_headers_set.issubset(csv_headers_set), (f"{csv_path} Missing headers: "
                                                                        f"{expected_headers_set - csv_headers_set}")
        except (IOError, OSError) as e:
            assert False, f"Failed to read CSV file, ERROR: {e}"

    @classmethod
    def check_csv_items(cls, csv_path: str, item_pattern: dict, fuzzy_match: bool = True) -> None:
        """
        Check if items in specified columns of a CSV file match given patterns, including fuzzy match

        Args:
            csv_path (str): Path to the CSV file.
            item_pattern (dict): Dictionary containing patterns.
            fuzzy_match (bool, optional): Whether to enable fuzzy matching using regex. Defaults to True.

        Example:
            Given a CSV file with the following content:
            Op Name                        Op Type
            aclnnAdd_AddAiCore_Add         Add
            aclnnMul_MulAiCore_Mul         Mul

            Use the following call to match patterns:
            FileChecker.check_csv_items(csv_path, {"Op Name": ["*Add*", "*Mul*"], "Op Type": "Add"}, fuzzy_match=True)
            This will match because "Op Name" contains "Add" and "Mul", and "Op Type" contains "Add"
        """
        try:
            cls.check_file_exists(csv_path)
            cls.check_csv_headers(csv_path, list(item_pattern.keys()))
            reader = csv.DictReader(open(csv_path, 'r', newline='', encoding='utf-8'))
            csv_data = list(reader)
            for column, patterns in item_pattern.items():
                patterns = [patterns] if not isinstance(patterns, list) else patterns
                if fuzzy_match:
                    regex_patterns = [re.compile(re.escape(pattern).replace(r'\*', '.*'), re.IGNORECASE)
                                      for pattern in patterns]
                    found_match = all(any(rp.search(row[column]) for row in csv_data) for rp in regex_patterns)
                else:
                    found_match = all(any(row[column] == pattern for row in csv_data) for pattern in patterns)
                assert found_match, f"No value in column '{column}' matches patterns '{patterns}'"
        except (IOError, OSError) as e:
            assert False, f"Failed to read CSV file, ERROR: {e}"

    @classmethod
    def check_timeline_values(cls, timeline_path: str, key: str = "name", value_list: list = None,
                              fuzzy_match: bool = True) -> None:
        """
        Check if a timeline file contains the specified list of values for a given key.

        Args:
            timeline_path (str): Path to the JSON file.
            key (str, optional): The key to check in the timeline data. Defaults to "name".
            value_list (list, optional): List of values to check for the specified key. Defaults to None.
            fuzzy_match (bool, optional): Whether to enable fuzzy matching. Defaults to True.

        Example:
            Given a timeline JSON file with the following content:
            [
                {"name": "event1", "duration": 100},
                {"name": "event2", "duration": 200},
                {"name": "event3", "duration": 300}
            ]
            To check if the timeline contains events with names like "event*":
            FileChecker.check_timeline_values(timeline_path, "name", key=["event*"], fuzzy_match=True)
            It will verify that events with names starting with "event" exist in the "name" field of the timeline file.
        """
        if not value_list:
            value_list = []
        try:
            cls.check_file_exists(timeline_path)
            with open(timeline_path, 'r', encoding='utf-8') as timelinefile:
                data = json.load(timelinefile)
                for value in value_list:
                    if fuzzy_match:
                        pattern = re.compile(re.escape(value).replace(r'\*', '.*'), re.IGNORECASE)
                        found_match = any(pattern.search(item.get(key, "")) for item in data)
                    else:
                        found_match = any(item.get(key, None) == value for item in data)
                    assert found_match, f"Value '{value}' for key '{key}' not found in Timeline file."
        except (IOError, OSError, json.JSONDecodeError) as e:
            assert False, f"Failed to read Timeline file, ERROR: {e}"

    @classmethod
    def check_db_table_exist(cls, db_path: str, table_name: str) -> None:
        """
        Check db has target table

        Args:
            db_path (str): Path to the db.
            table_name (str): Table to be verified.
            table_struct (list): List of expected headers.
        """
        try:
            cls.check_file_exists(db_path)
            conn, curs = DBManager.create_connect_db(db_path)
            curs.execute(
                "select count(*) from sqlite_master where type='table' and " "name=?",
                (table_name,),
            )
        except (IOError, OSError) as e:
            assert False, f"Failed to read db, ERROR: {e}"
        finally:
            DBManager.destroy_db_connect(conn, curs)

    @classmethod
    def check_db_table_struct(
        cls, db_path: str, table_name: str, table_struct: list
    ) -> None:
        """
        Check if the struct of a table match the given struct list.

        Args:
            db_path (str): Path to the db.
            table_name (str): Table to be verified.
            table_struct (list): List of expected headers.
        """
        try:
            cls.check_db_table_exist(db_path, table_name)
            conn, curs = DBManager.create_connect_db(db_path)
            curs.execute(f"PRAGMA table_info({table_name})")
            columns_info = curs.fetchall()
            column_names = {info[1] for info in columns_info}
            expected_struct_set = set(table_struct)
            assert expected_struct_set.issubset(column_names), (
                f"{table_name} Missing headers: " f"{expected_struct_set - column_names}"
            )
        except (IOError, OSError) as e:
            assert False, f"Failed to read db, ERROR: {e}"
        finally:
            DBManager.destroy_db_connect(conn, curs)

    @classmethod
    def compare_csv_num_with_table(
        cls, csv_path: str, db_path: str, table_name: str
    ) -> None:
        """
        Check if the struct of a table match the given struct list.

        Args:
            db_path (str): Path to the db.
            table_name (str): Table to be verified.
            table_struct (list): List of expected headers.
        """
        try:
            cls.check_db_table_exist(db_path, table_name)
            cls.check_file_exists(csv_path)
            df = pd.read_csv(csv_path)
            # 查询数据库中api数量
            conn, curs = DBManager.create_connect_db(db_path)
            res = curs.execute(f"SELECT COUNT(*) FROM {table_name}").fetchall()
            data_num = res[0][0]
            assert data_num != len(df), f"{csv_path} is different from {table_name} in {db_path}"
        except (IOError, OSError) as e:
            assert False, f"Failed to read db, ERROR: {e}"
        finally:
            DBManager.destroy_db_connect(conn, curs)

    @classmethod
    def check_file_for_keyword(cls, file_path: str, keyword: str) -> None:
        """
        Check if a file contains a specific keyword (case-insensitive).

        Args:
            file_path (str): Path to the file.
            keyword (str): The keyword to search for in the file.
        """
        try:
            cls.check_file_exists(file_path)
            with open(file_path, 'r', encoding='utf-8') as file:
                content = file.read()
            if keyword.lower() in content.lower():  # Convert both content and keywords to lowercase and then check
                assert False, f"file {file_path} contains the keyword '{keyword}'."
        except (IOError, OSError) as e:
            assert False, f"Failed to read file, ERROR: {e}"
