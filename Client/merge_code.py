import os
import fnmatch

def merge_code_files(root_dir, output_file):
    """
    지정된 폴더(root_dir) 내의 모든 C/C++ 소스코드와 헤더 파일을
    하나의 텍스트 파일(output_file)로 병합합니다.
    """
    # 합칠 파일의 확장자 목록
    patterns = ['*.cpp', '*.hpp', '*.c', '*.h']
    
    with open(output_file, 'w', encoding='utf-8') as outfile:
        # 폴더 내의 모든 하위 폴더와 파일을 탐색
        for dirpath, _, filenames in os.walk(root_dir):
            for filename in filenames:
                # 확장자가 패턴에 맞는지 확인
                if any(fnmatch.fnmatch(filename, pattern) for pattern in patterns):
                    filepath = os.path.join(dirpath, filename)
                    
                    try:
                        with open(filepath, 'r', encoding='utf-8') as infile:
                            content = infile.read()
                            
                            # AI가 파일 구분을 쉽게 할 수 있도록 구분자와 파일 경로를 적어줍니다.
                            outfile.write("\n\n" + "="*80 + "\n")
                            outfile.write(f"FILE: {filepath}\n")
                            outfile.write("="*80 + "\n\n")
                            
                            outfile.write(content)
                            print(f"병합 완료: {filepath}")
                            
                    except Exception as e:
                        print(f"파일 읽기 오류 ({filepath}): {e}")

if __name__ == '__main__':
    source_directory = '.'  
    
    output_filename = '정리파일.txt' 
    
    print("코드 병합을 시작합니다...")
    merge_code_files(source_directory, output_filename)
    print(f"\n모든 코드가 '{output_filename}' 파일에 성공적으로 병합되었습니다!")