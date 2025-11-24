use anyhow::Result;
use crate::DynoClient;
use super::utils;

#[derive(Debug)]
pub struct SysTraceConfig {
    pub systrace_start: bool,
    pub systrace_stop: bool,
    pub event_type: String,
    pub framework_list_path: String,
    pub cpu_list: String,
    pub log_file: String
}

impl SysTraceConfig {
    fn config(&self) -> String {
        format!(
            r#"SYSTRACE_START={}
SYSTRACE_STOP={}
EVENT_TYPE={}
FRAMEWORK_LIST_PATH={}
CPU_LIST={}
SYSTRACE_LOG_FILE={}"#,
            self.systrace_start,
            self.systrace_stop,
            self.event_type,
            self.framework_list_path,
            self.cpu_list,
            self.log_file
        )
    }
}

pub fn run_systrace(mut client: DynoClient, config: SysTraceConfig) -> Result<()> {
    let config_str = config.config();
    println!("sysTrace config = \n{}", config_str);
    let config_str = config_str.replace('\n', "\\n");

    let request_json = format!(
        r#"
{{
    "fn": "setKinetOnDemandRequest",
    "config": "{}",
    "job_id": 0,
    "pids": [0],
    "process_limit": 3
}}"#,
        config_str
    );

    utils::send_msg(&mut client, &request_json)?;
    let resp_str = utils::get_resp(&mut client)?;
    println!("response = {}", resp_str);

    Ok(())
}